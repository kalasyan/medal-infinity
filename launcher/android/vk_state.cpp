/* SPDX-License-Identifier: GPL-3.0-only
 * Stands between Eye of Providence and the Vulkan driver on Android (libvkfixn.so; build.py makes the renderer open it in place of libvulkan.so).
 * The renderer sets culling, depth test and so on for each draw and leaves out what has not changed. On an Adreno 740 (driver 676.53) some draws
 * then went missing after a change of pipeline: a face without its eyes, baskets without their cherries. On Qualcomm GPUs this sends those
 * settings again before the first draw after each pipeline change, only the ones that the pipeline declares as dynamic. Other GPUs are left alone.
 * VKFIX=off turns it off; VKFIX=stats writes what it does to the log. */
#define VK_NO_PROTOTYPES
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mutex>
#include <shared_mutex>
#include <unordered_map>
#include <vulkan/vulkan.h>

enum { CULL = 1, FACE = 2, TOPOLOGY = 4, DEPTH_TEST = 8, DEPTH_WRITE = 16, DEPTH_COMPARE = 32, STENCIL_TEST = 64, VIEWPORT = 128, SCISSOR = 256 };
struct State {
    uint32_t set = 0, dynamic = 0; bool dirty = false;
    VkCullModeFlags cull; VkFrontFace face; VkPrimitiveTopology topology; VkBool32 depthTest, depthWrite, stencilTest; VkCompareOp compare; VkViewport viewport; VkRect2D scissor;
};
static PFN_vkGetInstanceProcAddr next_instance; static PFN_vkGetDeviceProcAddr next_device; static PFN_vkGetPhysicalDeviceProperties properties;
static bool active, off, stats;
static std::shared_mutex pipes_lock, states_lock; static std::unordered_map<VkPipeline, uint32_t> pipes; static std::unordered_map<VkCommandBuffer, State*> states;
static long binds, fixed_binds, sent;

static State& state(VkCommandBuffer c) {
    static thread_local VkCommandBuffer last; static thread_local State* s;
    if (s && last == c) return *s;
    { std::shared_lock<std::shared_mutex> g(states_lock); auto i = states.find(c); if (i != states.end()) { last = c; return *(s = i->second); } }
    std::unique_lock<std::shared_mutex> g(states_lock); last = c; return *(s = states[c] = new State);
}
#define CALL VKAPI_ATTR void VKAPI_CALL
#define SETTING(Name, Type, field, bit) static PFN_vkCmdSet##Name real##Name; static CALL my##Name(VkCommandBuffer c, Type v) { State& s = state(c); s.field = v; s.set |= bit; real##Name(c, v); }
SETTING(CullMode, VkCullModeFlags, cull, CULL)
SETTING(FrontFace, VkFrontFace, face, FACE)
SETTING(PrimitiveTopology, VkPrimitiveTopology, topology, TOPOLOGY)
SETTING(DepthTestEnable, VkBool32, depthTest, DEPTH_TEST)
SETTING(DepthWriteEnable, VkBool32, depthWrite, DEPTH_WRITE)
SETTING(DepthCompareOp, VkCompareOp, compare, DEPTH_COMPARE)
SETTING(StencilTestEnable, VkBool32, stencilTest, STENCIL_TEST)
static PFN_vkCmdSetViewport realViewport; static PFN_vkCmdSetScissor realScissor; static PFN_vkCmdBindPipeline realBind; static PFN_vkBeginCommandBuffer realBegin;
static PFN_vkCmdDraw realDraw; static PFN_vkCmdDrawIndexed realDrawIndexed; static PFN_vkCmdDrawIndirect realDrawIndirect; static PFN_vkCmdDrawIndexedIndirect realDrawIndexedIndirect;
static PFN_vkCreateGraphicsPipelines realCreate; static PFN_vkDestroyPipeline realDestroy; static PFN_vkCreateDevice realDevice;

static CALL myViewport(VkCommandBuffer c, uint32_t first, uint32_t n, const VkViewport* v) { if (!first && n) { State& s = state(c); s.viewport = *v; s.set |= VIEWPORT; } realViewport(c, first, n, v); }
static CALL myScissor(VkCommandBuffer c, uint32_t first, uint32_t n, const VkRect2D* v) { if (!first && n) { State& s = state(c); s.scissor = *v; s.set |= SCISSOR; } realScissor(c, first, n, v); }
static VKAPI_ATTR VkResult VKAPI_CALL myBegin(VkCommandBuffer c, const VkCommandBufferBeginInfo* i) { State& s = state(c); s.set = s.dynamic = 0; s.dirty = false; return realBegin(c, i); }
static CALL myBind(VkCommandBuffer c, VkPipelineBindPoint point, VkPipeline p) {
    realBind(c, point, p); if (point != VK_PIPELINE_BIND_POINT_GRAPHICS) return;
    State& s = state(c); { std::shared_lock<std::shared_mutex> g(pipes_lock); auto i = pipes.find(p); s.dynamic = i == pipes.end() ? 0 : i->second; } s.dirty = true;
    if (stats) { if (s.set & (CULL | DEPTH_TEST | DEPTH_WRITE | DEPTH_COMPARE) & ~s.dynamic) __atomic_add_fetch(&fixed_binds, 1, __ATOMIC_RELAXED);
        long n = __atomic_add_fetch(&binds, 1, __ATOMIC_RELAXED); if (n % 500000 == 0) fprintf(stderr, "[vkfix] %ld pipeline changes, %ld to fixed settings, sent again %ld times\n", n, fixed_binds, sent); }
}
static void again(VkCommandBuffer c) {
    State& s = state(c); if (!s.dirty) return;
    s.dirty = false; if (!active) return;
    uint32_t w = s.set & s.dynamic; if (stats) __atomic_add_fetch(&sent, 1, __ATOMIC_RELAXED);
    if (w & CULL) realCullMode(c, s.cull);
    if (w & FACE) realFrontFace(c, s.face);
    if (w & TOPOLOGY) realPrimitiveTopology(c, s.topology);
    if (w & DEPTH_TEST) realDepthTestEnable(c, s.depthTest);
    if (w & DEPTH_WRITE) realDepthWriteEnable(c, s.depthWrite);
    if (w & DEPTH_COMPARE) realDepthCompareOp(c, s.compare);
    if (w & STENCIL_TEST) realStencilTestEnable(c, s.stencilTest);
    if (w & VIEWPORT) realViewport(c, 0, 1, &s.viewport);
    if (w & SCISSOR) realScissor(c, 0, 1, &s.scissor);
}
static CALL myDraw(VkCommandBuffer c, uint32_t a, uint32_t b, uint32_t d, uint32_t e) { again(c); realDraw(c, a, b, d, e); }
static CALL myDrawIndexed(VkCommandBuffer c, uint32_t a, uint32_t b, uint32_t d, int32_t e, uint32_t f) { again(c); realDrawIndexed(c, a, b, d, e, f); }
static CALL myDrawIndirect(VkCommandBuffer c, VkBuffer b, VkDeviceSize o, uint32_t n, uint32_t k) { again(c); realDrawIndirect(c, b, o, n, k); }
static CALL myDrawIndexedIndirect(VkCommandBuffer c, VkBuffer b, VkDeviceSize o, uint32_t n, uint32_t k) { again(c); realDrawIndexedIndirect(c, b, o, n, k); }

static uint32_t bit(VkDynamicState d) {
    switch (d) {
        case VK_DYNAMIC_STATE_CULL_MODE: return CULL;
        case VK_DYNAMIC_STATE_FRONT_FACE: return FACE;
        case VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY: return TOPOLOGY;
        case VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE: return DEPTH_TEST;
        case VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE: return DEPTH_WRITE;
        case VK_DYNAMIC_STATE_DEPTH_COMPARE_OP: return DEPTH_COMPARE;
        case VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE: return STENCIL_TEST;
        case VK_DYNAMIC_STATE_VIEWPORT: return VIEWPORT;
        case VK_DYNAMIC_STATE_SCISSOR: return SCISSOR;
        default: return 0;
    }
}
static VKAPI_ATTR VkResult VKAPI_CALL myCreate(VkDevice d, VkPipelineCache cache, uint32_t n, const VkGraphicsPipelineCreateInfo* info, const VkAllocationCallbacks* a, VkPipeline* out) {
    VkResult r = realCreate(d, cache, n, info, a, out); std::unique_lock<std::shared_mutex> g(pipes_lock);
    for (uint32_t i = 0; i < n; i++) if (out[i]) { uint32_t m = 0; if (auto* s = info[i].pDynamicState) for (uint32_t k = 0; k < s->dynamicStateCount; k++) m |= bit(s->pDynamicStates[k]); pipes[out[i]] = m; }
    return r;
}
static CALL myDestroy(VkDevice d, VkPipeline p, const VkAllocationCallbacks* a) { { std::unique_lock<std::shared_mutex> g(pipes_lock); pipes.erase(p); } realDestroy(d, p, a); }
static VKAPI_ATTR VkResult VKAPI_CALL myDevice(VkPhysicalDevice g, const VkDeviceCreateInfo* i, const VkAllocationCallbacks* a, VkDevice* o) {
    VkPhysicalDeviceProperties p = {}; if (properties) properties(g, &p);
    active = !off && p.vendorID == 0x5143; fprintf(stderr, "[vkfix] GPU maker %04x: draw settings sent again after a pipeline change: %s\n", p.vendorID, active ? "yes" : "no");
    return realDevice(g, i, a, o);
}

static PFN_vkVoidFunction take(const char* name, PFN_vkVoidFunction f) {
    if (!f) return f;
    char s[64]; size_t n = strlen(name); if (n >= sizeof s) return f;
    memcpy(s, name, n + 1); if (n > 3 && !strcmp(s + n - 3, "EXT")) s[n - 3] = 0;
#define TAKE(vk, real, mine) if (!strcmp(s, vk)) { real = (decltype(real))f; return (PFN_vkVoidFunction)mine; }
#define TAKE_SET(Name) TAKE("vkCmdSet" #Name, real##Name, my##Name)
    TAKE_SET(CullMode) TAKE_SET(FrontFace) TAKE_SET(PrimitiveTopology) TAKE_SET(DepthTestEnable) TAKE_SET(DepthWriteEnable) TAKE_SET(DepthCompareOp) TAKE_SET(StencilTestEnable) TAKE_SET(Viewport) TAKE_SET(Scissor)
    TAKE("vkCmdBindPipeline", realBind, myBind) TAKE("vkBeginCommandBuffer", realBegin, myBegin) TAKE("vkCmdDraw", realDraw, myDraw) TAKE("vkCmdDrawIndexed", realDrawIndexed, myDrawIndexed)
    TAKE("vkCmdDrawIndirect", realDrawIndirect, myDrawIndirect) TAKE("vkCmdDrawIndexedIndirect", realDrawIndexedIndirect, myDrawIndexedIndirect)
    TAKE("vkCreateGraphicsPipelines", realCreate, myCreate) TAKE("vkDestroyPipeline", realDestroy, myDestroy) TAKE("vkCreateDevice", realDevice, myDevice)
    return f;
}
static VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL device_proc(VkDevice d, const char* name) { return take(name, next_device(d, name)); }
extern "C" __attribute__((visibility("default"))) VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(VkInstance i, const char* name) {
    static std::once_flag once;
    std::call_once(once, [] {
        if (void* h = dlopen("libvulkan.so", RTLD_NOW)) next_instance = (PFN_vkGetInstanceProcAddr)dlsym(h, "vkGetInstanceProcAddr");
        const char* m = getenv("VKFIX"); off = m && strstr(m, "off"); stats = m && strstr(m, "stats");
    });
    if (!next_instance) return nullptr;
    PFN_vkVoidFunction f = next_instance(i, name);
    if (f && !strcmp(name, "vkGetInstanceProcAddr")) return (PFN_vkVoidFunction)vkGetInstanceProcAddr;
    if (f && !strcmp(name, "vkGetDeviceProcAddr")) { next_device = (PFN_vkGetDeviceProcAddr)f; return (PFN_vkVoidFunction)device_proc; }
    if (f && !strcmp(name, "vkCreateDevice")) properties = (PFN_vkGetPhysicalDeviceProperties)next_instance(i, "vkGetPhysicalDeviceProperties");
    return take(name, f);
}
