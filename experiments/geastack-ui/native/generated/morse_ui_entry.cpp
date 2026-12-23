#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include "gea_runtime.h"
struct gea_native_protocol_Console_v1;
struct gea_native_protocol_Float64ArrayConstructor_v1;
struct gea_native_protocol_Int32ArrayConstructor_v1;
struct gea_native_protocol_Math_v1;
struct gea_native_protocol_Uint32ArrayConstructor_v1;
struct gea_native_protocol_Uint8ArrayConstructor_v1;
extern gea::NativeHandle<gea_native_protocol_Console_v1> console;
namespace {
struct gea_class_decl_f0_390;
struct gea_class_decl_f10_31;
struct gea_class_decl_f2_654;
struct gea_class_decl_f4_175;
struct gea_class_decl_f5_97;
struct gea_class_decl_f6_55;
struct gea_class_decl_f8_357;
struct gea_record_type_403;
}  // namespace
namespace gea::detail {
template <> inline constexpr bool dynamicProtocolOmitted<gea::ArrayObject<gea::Ref<gea_class_decl_f2_654>>> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea::ArrayObject<gea::Ref<gea_class_decl_f5_97>>> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f0_390> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f10_31> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f2_654> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f4_175> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f5_97> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f6_55> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f8_357> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_record_type_403> = true;
}  // namespace gea::detail
namespace {
struct gea_class_decl_f0_390;
struct gea_class_decl_f10_31;
struct gea_class_decl_f2_654;
struct gea_class_decl_f4_175;
struct gea_class_decl_f5_97;
struct gea_class_decl_f6_55;
struct gea_class_decl_f8_357;
struct gea_record_type_403;
struct gea_class_decl_f0_390 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f0_390& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<false> {
    return {};
  }
  template <typename Self, typename F> static bool gea_eachOwnField(Self&, F&&) { return false; }
  bool gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& ) const {
    if (gea_key.isSymbol()) return false;
    return false;
  }
  bool gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& ) const {
    if (gea_key.isSymbol()) return false;
    return false;
  }
  void gea_freezeOwnFields() {
  }
  void gea_sealOwnFields() {
  }
  bool gea_ownFieldsFrozen() const {
    return true;
  }
  bool gea_ownFieldsSealed() const {
    return true;
  }
  void gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
  }
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& ) const {
    return true;
  }
};
struct gea_class_decl_f10_31 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f2_654>>> states;
  gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f5_97>>> buffers;
  gea::Ref<gea_class_decl_f8_357> controller{gea::Ref<gea_class_decl_f8_357>::undefined()};
  gea::Ref<gea_class_decl_f0_390> renderer{gea::Ref<gea_class_decl_f0_390>::undefined()};
  static inline bool gea_present_states = true;
  static inline bool gea_present_buffers = true;
  static inline bool gea_present_controller = true;
  static inline bool gea_present_renderer = true;
  static inline gea::NativeIndexAttributes gea_attributes_states;
  static inline gea::NativeIndexAttributes gea_attributes_buffers;
  static inline gea::NativeIndexAttributes gea_attributes_controller;
  static inline gea::NativeIndexAttributes gea_attributes_renderer;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f10_31& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(states)>::supported || gea::detail::TraceEdges<decltype(buffers)>::supported || gea::detail::TraceEdges<decltype(controller)>::supported || gea::detail::TraceEdges<decltype(renderer)>::supported> {
    gea::detail::traceRefs(value.states, visitor);
    gea::detail::traceRefs(value.buffers, visitor);
    gea::detail::traceRefs(value.controller, visitor);
    gea::detail::traceRefs(value.renderer, visitor);
    return {};
  }
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("states", self.gea_present_states, self.gea_attributes_states)
      || visit("buffers", self.gea_present_buffers, self.gea_attributes_buffers)
      || visit("controller", self.gea_present_controller, self.gea_attributes_controller)
      || visit("renderer", self.gea_present_renderer, self.gea_attributes_renderer);
  }
  bool gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const;
  bool gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const;
  void gea_freezeOwnFields();
  void gea_sealOwnFields();
  bool gea_ownFieldsFrozen() const;
  bool gea_ownFieldsSealed() const;
  void gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const;
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const;
};
struct gea_class_decl_f2_654 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  double depth;
  double gate;
  double mix;
  double swing;
  double internalBpm;
  double effectiveBpm;
  double syncEnabled;
  double divisionIndex;
  double activeLength;
  double shapeId;
  double stereoMode;
  double selectedBank;
  double chainMode;
  double quantize;
  double bypass;
  double presetIndex;
  double gridPage;
  double editingChannel;
  double playheadStep;
  double stepPhase;
  double cycleProgress;
  double playingBank;
  double pendingBank;
  double hostSyncActive;
  double isPlaying;
  double envL;
  double envR;
  gea::Ref<gea::TypedArray<uint8_t>> stepEnabled;
  gea::Ref<gea::TypedArray<uint8_t>> stepTie;
  gea::Ref<gea::TypedArray<uint8_t>> stepRatchet;
  gea::Ref<gea::TypedArray<double>> stepLevel;
  gea::Ref<gea::TypedArray<double>> stepGateOverride;
  double activeDragKnob;
  double dragStartY;
  double dragLastY;
  double dragStartValue;
  double dragCurrentValue;
  double dragFineActive;
  double hoverTarget;
  double pressedTarget;
  gea::Ref<gea_class_decl_f6_55> events{gea::Ref<gea_class_decl_f6_55>::undefined()};
  gea::Ref<gea_class_decl_f4_175> dirtyRegion{gea::Ref<gea_class_decl_f4_175>::undefined()};
  double dirty;
  double revision;
  static inline bool gea_present_depth = true;
  static inline bool gea_present_gate = true;
  static inline bool gea_present_mix = true;
  static inline bool gea_present_swing = true;
  static inline bool gea_present_internalBpm = true;
  static inline bool gea_present_effectiveBpm = true;
  static inline bool gea_present_syncEnabled = true;
  static inline bool gea_present_divisionIndex = true;
  static inline bool gea_present_activeLength = true;
  static inline bool gea_present_shapeId = true;
  static inline bool gea_present_stereoMode = true;
  static inline bool gea_present_selectedBank = true;
  static inline bool gea_present_chainMode = true;
  static inline bool gea_present_quantize = true;
  static inline bool gea_present_bypass = true;
  static inline bool gea_present_presetIndex = true;
  static inline bool gea_present_gridPage = true;
  static inline bool gea_present_editingChannel = true;
  static inline bool gea_present_playheadStep = true;
  static inline bool gea_present_stepPhase = true;
  static inline bool gea_present_cycleProgress = true;
  static inline bool gea_present_playingBank = true;
  static inline bool gea_present_pendingBank = true;
  static inline bool gea_present_hostSyncActive = true;
  static inline bool gea_present_isPlaying = true;
  static inline bool gea_present_envL = true;
  static inline bool gea_present_envR = true;
  static inline bool gea_present_stepEnabled = true;
  static inline bool gea_present_stepTie = true;
  static inline bool gea_present_stepRatchet = true;
  static inline bool gea_present_stepLevel = true;
  static inline bool gea_present_stepGateOverride = true;
  static inline bool gea_present_activeDragKnob = true;
  static inline bool gea_present_dragStartY = true;
  static inline bool gea_present_dragLastY = true;
  static inline bool gea_present_dragStartValue = true;
  static inline bool gea_present_dragCurrentValue = true;
  static inline bool gea_present_dragFineActive = true;
  static inline bool gea_present_hoverTarget = true;
  static inline bool gea_present_pressedTarget = true;
  static inline bool gea_present_events = true;
  static inline bool gea_present_dirtyRegion = true;
  static inline bool gea_present_dirty = true;
  static inline bool gea_present_revision = true;
  static inline gea::NativeIndexAttributes gea_attributes_depth;
  static inline gea::NativeIndexAttributes gea_attributes_gate;
  static inline gea::NativeIndexAttributes gea_attributes_mix;
  static inline gea::NativeIndexAttributes gea_attributes_swing;
  static inline gea::NativeIndexAttributes gea_attributes_internalBpm;
  static inline gea::NativeIndexAttributes gea_attributes_effectiveBpm;
  static inline gea::NativeIndexAttributes gea_attributes_syncEnabled;
  static inline gea::NativeIndexAttributes gea_attributes_divisionIndex;
  static inline gea::NativeIndexAttributes gea_attributes_activeLength;
  static inline gea::NativeIndexAttributes gea_attributes_shapeId;
  static inline gea::NativeIndexAttributes gea_attributes_stereoMode;
  static inline gea::NativeIndexAttributes gea_attributes_selectedBank;
  static inline gea::NativeIndexAttributes gea_attributes_chainMode;
  static inline gea::NativeIndexAttributes gea_attributes_quantize;
  static inline gea::NativeIndexAttributes gea_attributes_bypass;
  static inline gea::NativeIndexAttributes gea_attributes_presetIndex;
  static inline gea::NativeIndexAttributes gea_attributes_gridPage;
  static inline gea::NativeIndexAttributes gea_attributes_editingChannel;
  static inline gea::NativeIndexAttributes gea_attributes_playheadStep;
  static inline gea::NativeIndexAttributes gea_attributes_stepPhase;
  static inline gea::NativeIndexAttributes gea_attributes_cycleProgress;
  static inline gea::NativeIndexAttributes gea_attributes_playingBank;
  static inline gea::NativeIndexAttributes gea_attributes_pendingBank;
  static inline gea::NativeIndexAttributes gea_attributes_hostSyncActive;
  static inline gea::NativeIndexAttributes gea_attributes_isPlaying;
  static inline gea::NativeIndexAttributes gea_attributes_envL;
  static inline gea::NativeIndexAttributes gea_attributes_envR;
  static inline gea::NativeIndexAttributes gea_attributes_stepEnabled;
  static inline gea::NativeIndexAttributes gea_attributes_stepTie;
  static inline gea::NativeIndexAttributes gea_attributes_stepRatchet;
  static inline gea::NativeIndexAttributes gea_attributes_stepLevel;
  static inline gea::NativeIndexAttributes gea_attributes_stepGateOverride;
  static inline gea::NativeIndexAttributes gea_attributes_activeDragKnob;
  static inline gea::NativeIndexAttributes gea_attributes_dragStartY;
  static inline gea::NativeIndexAttributes gea_attributes_dragLastY;
  static inline gea::NativeIndexAttributes gea_attributes_dragStartValue;
  static inline gea::NativeIndexAttributes gea_attributes_dragCurrentValue;
  static inline gea::NativeIndexAttributes gea_attributes_dragFineActive;
  static inline gea::NativeIndexAttributes gea_attributes_hoverTarget;
  static inline gea::NativeIndexAttributes gea_attributes_pressedTarget;
  static inline gea::NativeIndexAttributes gea_attributes_events;
  static inline gea::NativeIndexAttributes gea_attributes_dirtyRegion;
  static inline gea::NativeIndexAttributes gea_attributes_dirty;
  static inline gea::NativeIndexAttributes gea_attributes_revision;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f2_654& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(depth)>::supported || gea::detail::TraceEdges<decltype(gate)>::supported || gea::detail::TraceEdges<decltype(mix)>::supported || gea::detail::TraceEdges<decltype(swing)>::supported || gea::detail::TraceEdges<decltype(internalBpm)>::supported || gea::detail::TraceEdges<decltype(effectiveBpm)>::supported || gea::detail::TraceEdges<decltype(syncEnabled)>::supported || gea::detail::TraceEdges<decltype(divisionIndex)>::supported || gea::detail::TraceEdges<decltype(activeLength)>::supported || gea::detail::TraceEdges<decltype(shapeId)>::supported || gea::detail::TraceEdges<decltype(stereoMode)>::supported || gea::detail::TraceEdges<decltype(selectedBank)>::supported || gea::detail::TraceEdges<decltype(chainMode)>::supported || gea::detail::TraceEdges<decltype(quantize)>::supported || gea::detail::TraceEdges<decltype(bypass)>::supported || gea::detail::TraceEdges<decltype(presetIndex)>::supported || gea::detail::TraceEdges<decltype(gridPage)>::supported || gea::detail::TraceEdges<decltype(editingChannel)>::supported || gea::detail::TraceEdges<decltype(playheadStep)>::supported || gea::detail::TraceEdges<decltype(stepPhase)>::supported || gea::detail::TraceEdges<decltype(cycleProgress)>::supported || gea::detail::TraceEdges<decltype(playingBank)>::supported || gea::detail::TraceEdges<decltype(pendingBank)>::supported || gea::detail::TraceEdges<decltype(hostSyncActive)>::supported || gea::detail::TraceEdges<decltype(isPlaying)>::supported || gea::detail::TraceEdges<decltype(envL)>::supported || gea::detail::TraceEdges<decltype(envR)>::supported || gea::detail::TraceEdges<decltype(stepEnabled)>::supported || gea::detail::TraceEdges<decltype(stepTie)>::supported || gea::detail::TraceEdges<decltype(stepRatchet)>::supported || gea::detail::TraceEdges<decltype(stepLevel)>::supported || gea::detail::TraceEdges<decltype(stepGateOverride)>::supported || gea::detail::TraceEdges<decltype(activeDragKnob)>::supported || gea::detail::TraceEdges<decltype(dragStartY)>::supported || gea::detail::TraceEdges<decltype(dragLastY)>::supported || gea::detail::TraceEdges<decltype(dragStartValue)>::supported || gea::detail::TraceEdges<decltype(dragCurrentValue)>::supported || gea::detail::TraceEdges<decltype(dragFineActive)>::supported || gea::detail::TraceEdges<decltype(hoverTarget)>::supported || gea::detail::TraceEdges<decltype(pressedTarget)>::supported || gea::detail::TraceEdges<decltype(events)>::supported || gea::detail::TraceEdges<decltype(dirtyRegion)>::supported || gea::detail::TraceEdges<decltype(dirty)>::supported || gea::detail::TraceEdges<decltype(revision)>::supported> {
    gea::detail::traceRefs(value.depth, visitor);
    gea::detail::traceRefs(value.gate, visitor);
    gea::detail::traceRefs(value.mix, visitor);
    gea::detail::traceRefs(value.swing, visitor);
    gea::detail::traceRefs(value.internalBpm, visitor);
    gea::detail::traceRefs(value.effectiveBpm, visitor);
    gea::detail::traceRefs(value.syncEnabled, visitor);
    gea::detail::traceRefs(value.divisionIndex, visitor);
    gea::detail::traceRefs(value.activeLength, visitor);
    gea::detail::traceRefs(value.shapeId, visitor);
    gea::detail::traceRefs(value.stereoMode, visitor);
    gea::detail::traceRefs(value.selectedBank, visitor);
    gea::detail::traceRefs(value.chainMode, visitor);
    gea::detail::traceRefs(value.quantize, visitor);
    gea::detail::traceRefs(value.bypass, visitor);
    gea::detail::traceRefs(value.presetIndex, visitor);
    gea::detail::traceRefs(value.gridPage, visitor);
    gea::detail::traceRefs(value.editingChannel, visitor);
    gea::detail::traceRefs(value.playheadStep, visitor);
    gea::detail::traceRefs(value.stepPhase, visitor);
    gea::detail::traceRefs(value.cycleProgress, visitor);
    gea::detail::traceRefs(value.playingBank, visitor);
    gea::detail::traceRefs(value.pendingBank, visitor);
    gea::detail::traceRefs(value.hostSyncActive, visitor);
    gea::detail::traceRefs(value.isPlaying, visitor);
    gea::detail::traceRefs(value.envL, visitor);
    gea::detail::traceRefs(value.envR, visitor);
    gea::detail::traceRefs(value.stepEnabled, visitor);
    gea::detail::traceRefs(value.stepTie, visitor);
    gea::detail::traceRefs(value.stepRatchet, visitor);
    gea::detail::traceRefs(value.stepLevel, visitor);
    gea::detail::traceRefs(value.stepGateOverride, visitor);
    gea::detail::traceRefs(value.activeDragKnob, visitor);
    gea::detail::traceRefs(value.dragStartY, visitor);
    gea::detail::traceRefs(value.dragLastY, visitor);
    gea::detail::traceRefs(value.dragStartValue, visitor);
    gea::detail::traceRefs(value.dragCurrentValue, visitor);
    gea::detail::traceRefs(value.dragFineActive, visitor);
    gea::detail::traceRefs(value.hoverTarget, visitor);
    gea::detail::traceRefs(value.pressedTarget, visitor);
    gea::detail::traceRefs(value.events, visitor);
    gea::detail::traceRefs(value.dirtyRegion, visitor);
    gea::detail::traceRefs(value.dirty, visitor);
    gea::detail::traceRefs(value.revision, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_class_decl_f2_654> gea_stringFieldMetadata[] = {
    {"depth", &gea_class_decl_f2_654::gea_present_depth, &gea_class_decl_f2_654::gea_attributes_depth},
    {"gate", &gea_class_decl_f2_654::gea_present_gate, &gea_class_decl_f2_654::gea_attributes_gate},
    {"mix", &gea_class_decl_f2_654::gea_present_mix, &gea_class_decl_f2_654::gea_attributes_mix},
    {"swing", &gea_class_decl_f2_654::gea_present_swing, &gea_class_decl_f2_654::gea_attributes_swing},
    {"internalBpm", &gea_class_decl_f2_654::gea_present_internalBpm, &gea_class_decl_f2_654::gea_attributes_internalBpm},
    {"effectiveBpm", &gea_class_decl_f2_654::gea_present_effectiveBpm, &gea_class_decl_f2_654::gea_attributes_effectiveBpm},
    {"syncEnabled", &gea_class_decl_f2_654::gea_present_syncEnabled, &gea_class_decl_f2_654::gea_attributes_syncEnabled},
    {"divisionIndex", &gea_class_decl_f2_654::gea_present_divisionIndex, &gea_class_decl_f2_654::gea_attributes_divisionIndex},
    {"activeLength", &gea_class_decl_f2_654::gea_present_activeLength, &gea_class_decl_f2_654::gea_attributes_activeLength},
    {"shapeId", &gea_class_decl_f2_654::gea_present_shapeId, &gea_class_decl_f2_654::gea_attributes_shapeId},
    {"stereoMode", &gea_class_decl_f2_654::gea_present_stereoMode, &gea_class_decl_f2_654::gea_attributes_stereoMode},
    {"selectedBank", &gea_class_decl_f2_654::gea_present_selectedBank, &gea_class_decl_f2_654::gea_attributes_selectedBank},
    {"chainMode", &gea_class_decl_f2_654::gea_present_chainMode, &gea_class_decl_f2_654::gea_attributes_chainMode},
    {"quantize", &gea_class_decl_f2_654::gea_present_quantize, &gea_class_decl_f2_654::gea_attributes_quantize},
    {"bypass", &gea_class_decl_f2_654::gea_present_bypass, &gea_class_decl_f2_654::gea_attributes_bypass},
    {"presetIndex", &gea_class_decl_f2_654::gea_present_presetIndex, &gea_class_decl_f2_654::gea_attributes_presetIndex},
    {"gridPage", &gea_class_decl_f2_654::gea_present_gridPage, &gea_class_decl_f2_654::gea_attributes_gridPage},
    {"editingChannel", &gea_class_decl_f2_654::gea_present_editingChannel, &gea_class_decl_f2_654::gea_attributes_editingChannel},
    {"playheadStep", &gea_class_decl_f2_654::gea_present_playheadStep, &gea_class_decl_f2_654::gea_attributes_playheadStep},
    {"stepPhase", &gea_class_decl_f2_654::gea_present_stepPhase, &gea_class_decl_f2_654::gea_attributes_stepPhase},
    {"cycleProgress", &gea_class_decl_f2_654::gea_present_cycleProgress, &gea_class_decl_f2_654::gea_attributes_cycleProgress},
    {"playingBank", &gea_class_decl_f2_654::gea_present_playingBank, &gea_class_decl_f2_654::gea_attributes_playingBank},
    {"pendingBank", &gea_class_decl_f2_654::gea_present_pendingBank, &gea_class_decl_f2_654::gea_attributes_pendingBank},
    {"hostSyncActive", &gea_class_decl_f2_654::gea_present_hostSyncActive, &gea_class_decl_f2_654::gea_attributes_hostSyncActive},
    {"isPlaying", &gea_class_decl_f2_654::gea_present_isPlaying, &gea_class_decl_f2_654::gea_attributes_isPlaying},
    {"envL", &gea_class_decl_f2_654::gea_present_envL, &gea_class_decl_f2_654::gea_attributes_envL},
    {"envR", &gea_class_decl_f2_654::gea_present_envR, &gea_class_decl_f2_654::gea_attributes_envR},
    {"stepEnabled", &gea_class_decl_f2_654::gea_present_stepEnabled, &gea_class_decl_f2_654::gea_attributes_stepEnabled},
    {"stepTie", &gea_class_decl_f2_654::gea_present_stepTie, &gea_class_decl_f2_654::gea_attributes_stepTie},
    {"stepRatchet", &gea_class_decl_f2_654::gea_present_stepRatchet, &gea_class_decl_f2_654::gea_attributes_stepRatchet},
    {"stepLevel", &gea_class_decl_f2_654::gea_present_stepLevel, &gea_class_decl_f2_654::gea_attributes_stepLevel},
    {"stepGateOverride", &gea_class_decl_f2_654::gea_present_stepGateOverride, &gea_class_decl_f2_654::gea_attributes_stepGateOverride},
    {"activeDragKnob", &gea_class_decl_f2_654::gea_present_activeDragKnob, &gea_class_decl_f2_654::gea_attributes_activeDragKnob},
    {"dragStartY", &gea_class_decl_f2_654::gea_present_dragStartY, &gea_class_decl_f2_654::gea_attributes_dragStartY},
    {"dragLastY", &gea_class_decl_f2_654::gea_present_dragLastY, &gea_class_decl_f2_654::gea_attributes_dragLastY},
    {"dragStartValue", &gea_class_decl_f2_654::gea_present_dragStartValue, &gea_class_decl_f2_654::gea_attributes_dragStartValue},
    {"dragCurrentValue", &gea_class_decl_f2_654::gea_present_dragCurrentValue, &gea_class_decl_f2_654::gea_attributes_dragCurrentValue},
    {"dragFineActive", &gea_class_decl_f2_654::gea_present_dragFineActive, &gea_class_decl_f2_654::gea_attributes_dragFineActive},
    {"hoverTarget", &gea_class_decl_f2_654::gea_present_hoverTarget, &gea_class_decl_f2_654::gea_attributes_hoverTarget},
    {"pressedTarget", &gea_class_decl_f2_654::gea_present_pressedTarget, &gea_class_decl_f2_654::gea_attributes_pressedTarget},
    {"events", &gea_class_decl_f2_654::gea_present_events, &gea_class_decl_f2_654::gea_attributes_events},
    {"dirtyRegion", &gea_class_decl_f2_654::gea_present_dirtyRegion, &gea_class_decl_f2_654::gea_attributes_dirtyRegion},
    {"dirty", &gea_class_decl_f2_654::gea_present_dirty, &gea_class_decl_f2_654::gea_attributes_dirty},
    {"revision", &gea_class_decl_f2_654::gea_present_revision, &gea_class_decl_f2_654::gea_attributes_revision},
  };
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("depth", self.gea_present_depth, self.gea_attributes_depth)
      || visit("gate", self.gea_present_gate, self.gea_attributes_gate)
      || visit("mix", self.gea_present_mix, self.gea_attributes_mix)
      || visit("swing", self.gea_present_swing, self.gea_attributes_swing)
      || visit("internalBpm", self.gea_present_internalBpm, self.gea_attributes_internalBpm)
      || visit("effectiveBpm", self.gea_present_effectiveBpm, self.gea_attributes_effectiveBpm)
      || visit("syncEnabled", self.gea_present_syncEnabled, self.gea_attributes_syncEnabled)
      || visit("divisionIndex", self.gea_present_divisionIndex, self.gea_attributes_divisionIndex)
      || visit("activeLength", self.gea_present_activeLength, self.gea_attributes_activeLength)
      || visit("shapeId", self.gea_present_shapeId, self.gea_attributes_shapeId)
      || visit("stereoMode", self.gea_present_stereoMode, self.gea_attributes_stereoMode)
      || visit("selectedBank", self.gea_present_selectedBank, self.gea_attributes_selectedBank)
      || visit("chainMode", self.gea_present_chainMode, self.gea_attributes_chainMode)
      || visit("quantize", self.gea_present_quantize, self.gea_attributes_quantize)
      || visit("bypass", self.gea_present_bypass, self.gea_attributes_bypass)
      || visit("presetIndex", self.gea_present_presetIndex, self.gea_attributes_presetIndex)
      || visit("gridPage", self.gea_present_gridPage, self.gea_attributes_gridPage)
      || visit("editingChannel", self.gea_present_editingChannel, self.gea_attributes_editingChannel)
      || visit("playheadStep", self.gea_present_playheadStep, self.gea_attributes_playheadStep)
      || visit("stepPhase", self.gea_present_stepPhase, self.gea_attributes_stepPhase)
      || visit("cycleProgress", self.gea_present_cycleProgress, self.gea_attributes_cycleProgress)
      || visit("playingBank", self.gea_present_playingBank, self.gea_attributes_playingBank)
      || visit("pendingBank", self.gea_present_pendingBank, self.gea_attributes_pendingBank)
      || visit("hostSyncActive", self.gea_present_hostSyncActive, self.gea_attributes_hostSyncActive)
      || visit("isPlaying", self.gea_present_isPlaying, self.gea_attributes_isPlaying)
      || visit("envL", self.gea_present_envL, self.gea_attributes_envL)
      || visit("envR", self.gea_present_envR, self.gea_attributes_envR)
      || visit("stepEnabled", self.gea_present_stepEnabled, self.gea_attributes_stepEnabled)
      || visit("stepTie", self.gea_present_stepTie, self.gea_attributes_stepTie)
      || visit("stepRatchet", self.gea_present_stepRatchet, self.gea_attributes_stepRatchet)
      || visit("stepLevel", self.gea_present_stepLevel, self.gea_attributes_stepLevel)
      || visit("stepGateOverride", self.gea_present_stepGateOverride, self.gea_attributes_stepGateOverride)
      || visit("activeDragKnob", self.gea_present_activeDragKnob, self.gea_attributes_activeDragKnob)
      || visit("dragStartY", self.gea_present_dragStartY, self.gea_attributes_dragStartY)
      || visit("dragLastY", self.gea_present_dragLastY, self.gea_attributes_dragLastY)
      || visit("dragStartValue", self.gea_present_dragStartValue, self.gea_attributes_dragStartValue)
      || visit("dragCurrentValue", self.gea_present_dragCurrentValue, self.gea_attributes_dragCurrentValue)
      || visit("dragFineActive", self.gea_present_dragFineActive, self.gea_attributes_dragFineActive)
      || visit("hoverTarget", self.gea_present_hoverTarget, self.gea_attributes_hoverTarget)
      || visit("pressedTarget", self.gea_present_pressedTarget, self.gea_attributes_pressedTarget)
      || visit("events", self.gea_present_events, self.gea_attributes_events)
      || visit("dirtyRegion", self.gea_present_dirtyRegion, self.gea_attributes_dirtyRegion)
      || visit("dirty", self.gea_present_dirty, self.gea_attributes_dirty)
      || visit("revision", self.gea_present_revision, self.gea_attributes_revision);
  }
  bool gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const;
  bool gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const;
  void gea_freezeOwnFields();
  void gea_sealOwnFields();
  bool gea_ownFieldsFrozen() const;
  bool gea_ownFieldsSealed() const;
  void gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const;
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const;
};
struct gea_class_decl_f4_175 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  long long hasDirty;
  long long isFull;
  long long x0;
  long long y0;
  double x1;
  long long y1;
  static inline bool gea_present_hasDirty = true;
  static inline bool gea_present_isFull = true;
  static inline bool gea_present_x0 = true;
  static inline bool gea_present_y0 = true;
  static inline bool gea_present_x1 = true;
  static inline bool gea_present_y1 = true;
  static inline gea::NativeIndexAttributes gea_attributes_hasDirty;
  static inline gea::NativeIndexAttributes gea_attributes_isFull;
  static inline gea::NativeIndexAttributes gea_attributes_x0;
  static inline gea::NativeIndexAttributes gea_attributes_y0;
  static inline gea::NativeIndexAttributes gea_attributes_x1;
  static inline gea::NativeIndexAttributes gea_attributes_y1;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f4_175& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(hasDirty)>::supported || gea::detail::TraceEdges<decltype(isFull)>::supported || gea::detail::TraceEdges<decltype(x0)>::supported || gea::detail::TraceEdges<decltype(y0)>::supported || gea::detail::TraceEdges<decltype(x1)>::supported || gea::detail::TraceEdges<decltype(y1)>::supported> {
    gea::detail::traceRefs(value.hasDirty, visitor);
    gea::detail::traceRefs(value.isFull, visitor);
    gea::detail::traceRefs(value.x0, visitor);
    gea::detail::traceRefs(value.y0, visitor);
    gea::detail::traceRefs(value.x1, visitor);
    gea::detail::traceRefs(value.y1, visitor);
    return {};
  }
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("hasDirty", self.gea_present_hasDirty, self.gea_attributes_hasDirty)
      || visit("isFull", self.gea_present_isFull, self.gea_attributes_isFull)
      || visit("x0", self.gea_present_x0, self.gea_attributes_x0)
      || visit("y0", self.gea_present_y0, self.gea_attributes_y0)
      || visit("x1", self.gea_present_x1, self.gea_attributes_x1)
      || visit("y1", self.gea_present_y1, self.gea_attributes_y1);
  }
  bool gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
  }
  bool gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
  }
  void gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
  }
  void gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
  }
  bool gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
  }
  bool gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
  }
  void gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    if (gea_present_hasDirty) gea_declared.push_back(gea::PropertyKey::string("hasDirty"));
    if (gea_present_isFull) gea_declared.push_back(gea::PropertyKey::string("isFull"));
    if (gea_present_x0) gea_declared.push_back(gea::PropertyKey::string("x0"));
    if (gea_present_y0) gea_declared.push_back(gea::PropertyKey::string("y0"));
    if (gea_present_x1) gea_declared.push_back(gea::PropertyKey::string("x1"));
    if (gea_present_y1) gea_declared.push_back(gea::PropertyKey::string("y1"));
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
  }
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    if (gea_present_hasDirty && gea_attributes_hasDirty.enumerable) gea_out.push_back("hasDirty");
    if (gea_present_isFull && gea_attributes_isFull.enumerable) gea_out.push_back("isFull");
    if (gea_present_x0 && gea_attributes_x0.enumerable) gea_out.push_back("x0");
    if (gea_present_y0 && gea_attributes_y0.enumerable) gea_out.push_back("y0");
    if (gea_present_x1 && gea_attributes_x1.enumerable) gea_out.push_back("x1");
    if (gea_present_y1 && gea_attributes_y1.enumerable) gea_out.push_back("y1");
    return true;
  }
};
struct gea_class_decl_f5_97 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  double capacity;
  double count;
  gea::Ref<gea::TypedArray<int32_t>> opcodes;
  gea::Ref<gea::TypedArray<double>> x;
  gea::Ref<gea::TypedArray<double>> y;
  gea::Ref<gea::TypedArray<double>> w;
  gea::Ref<gea::TypedArray<double>> h;
  gea::Ref<gea::TypedArray<double>> p0;
  gea::Ref<gea::TypedArray<double>> p1;
  gea::Ref<gea::TypedArray<double>> p2;
  gea::Ref<gea::TypedArray<uint32_t>> color;
  gea::Ref<gea::TypedArray<uint32_t>> color2;
  gea::Ref<gea::TypedArray<int32_t>> textOffset;
  gea::Ref<gea::TypedArray<int32_t>> textLength;
  gea::Ref<gea::TypedArray<uint8_t>> textArena;
  double textArenaUsed;
  static inline bool gea_present_capacity = true;
  static inline bool gea_present_count = true;
  static inline bool gea_present_opcodes = true;
  static inline bool gea_present_x = true;
  static inline bool gea_present_y = true;
  static inline bool gea_present_w = true;
  static inline bool gea_present_h = true;
  static inline bool gea_present_p0 = true;
  static inline bool gea_present_p1 = true;
  static inline bool gea_present_p2 = true;
  static inline bool gea_present_color = true;
  static inline bool gea_present_color2 = true;
  static inline bool gea_present_textOffset = true;
  static inline bool gea_present_textLength = true;
  static inline bool gea_present_textArena = true;
  static inline bool gea_present_textArenaUsed = true;
  static inline gea::NativeIndexAttributes gea_attributes_capacity;
  static inline gea::NativeIndexAttributes gea_attributes_count;
  static inline gea::NativeIndexAttributes gea_attributes_opcodes;
  static inline gea::NativeIndexAttributes gea_attributes_x;
  static inline gea::NativeIndexAttributes gea_attributes_y;
  static inline gea::NativeIndexAttributes gea_attributes_w;
  static inline gea::NativeIndexAttributes gea_attributes_h;
  static inline gea::NativeIndexAttributes gea_attributes_p0;
  static inline gea::NativeIndexAttributes gea_attributes_p1;
  static inline gea::NativeIndexAttributes gea_attributes_p2;
  static inline gea::NativeIndexAttributes gea_attributes_color;
  static inline gea::NativeIndexAttributes gea_attributes_color2;
  static inline gea::NativeIndexAttributes gea_attributes_textOffset;
  static inline gea::NativeIndexAttributes gea_attributes_textLength;
  static inline gea::NativeIndexAttributes gea_attributes_textArena;
  static inline gea::NativeIndexAttributes gea_attributes_textArenaUsed;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f5_97& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(capacity)>::supported || gea::detail::TraceEdges<decltype(count)>::supported || gea::detail::TraceEdges<decltype(opcodes)>::supported || gea::detail::TraceEdges<decltype(x)>::supported || gea::detail::TraceEdges<decltype(y)>::supported || gea::detail::TraceEdges<decltype(w)>::supported || gea::detail::TraceEdges<decltype(h)>::supported || gea::detail::TraceEdges<decltype(p0)>::supported || gea::detail::TraceEdges<decltype(p1)>::supported || gea::detail::TraceEdges<decltype(p2)>::supported || gea::detail::TraceEdges<decltype(color)>::supported || gea::detail::TraceEdges<decltype(color2)>::supported || gea::detail::TraceEdges<decltype(textOffset)>::supported || gea::detail::TraceEdges<decltype(textLength)>::supported || gea::detail::TraceEdges<decltype(textArena)>::supported || gea::detail::TraceEdges<decltype(textArenaUsed)>::supported> {
    gea::detail::traceRefs(value.capacity, visitor);
    gea::detail::traceRefs(value.count, visitor);
    gea::detail::traceRefs(value.opcodes, visitor);
    gea::detail::traceRefs(value.x, visitor);
    gea::detail::traceRefs(value.y, visitor);
    gea::detail::traceRefs(value.w, visitor);
    gea::detail::traceRefs(value.h, visitor);
    gea::detail::traceRefs(value.p0, visitor);
    gea::detail::traceRefs(value.p1, visitor);
    gea::detail::traceRefs(value.p2, visitor);
    gea::detail::traceRefs(value.color, visitor);
    gea::detail::traceRefs(value.color2, visitor);
    gea::detail::traceRefs(value.textOffset, visitor);
    gea::detail::traceRefs(value.textLength, visitor);
    gea::detail::traceRefs(value.textArena, visitor);
    gea::detail::traceRefs(value.textArenaUsed, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_class_decl_f5_97> gea_stringFieldMetadata[] = {
    {"capacity", &gea_class_decl_f5_97::gea_present_capacity, &gea_class_decl_f5_97::gea_attributes_capacity},
    {"count", &gea_class_decl_f5_97::gea_present_count, &gea_class_decl_f5_97::gea_attributes_count},
    {"opcodes", &gea_class_decl_f5_97::gea_present_opcodes, &gea_class_decl_f5_97::gea_attributes_opcodes},
    {"x", &gea_class_decl_f5_97::gea_present_x, &gea_class_decl_f5_97::gea_attributes_x},
    {"y", &gea_class_decl_f5_97::gea_present_y, &gea_class_decl_f5_97::gea_attributes_y},
    {"w", &gea_class_decl_f5_97::gea_present_w, &gea_class_decl_f5_97::gea_attributes_w},
    {"h", &gea_class_decl_f5_97::gea_present_h, &gea_class_decl_f5_97::gea_attributes_h},
    {"p0", &gea_class_decl_f5_97::gea_present_p0, &gea_class_decl_f5_97::gea_attributes_p0},
    {"p1", &gea_class_decl_f5_97::gea_present_p1, &gea_class_decl_f5_97::gea_attributes_p1},
    {"p2", &gea_class_decl_f5_97::gea_present_p2, &gea_class_decl_f5_97::gea_attributes_p2},
    {"color", &gea_class_decl_f5_97::gea_present_color, &gea_class_decl_f5_97::gea_attributes_color},
    {"color2", &gea_class_decl_f5_97::gea_present_color2, &gea_class_decl_f5_97::gea_attributes_color2},
    {"textOffset", &gea_class_decl_f5_97::gea_present_textOffset, &gea_class_decl_f5_97::gea_attributes_textOffset},
    {"textLength", &gea_class_decl_f5_97::gea_present_textLength, &gea_class_decl_f5_97::gea_attributes_textLength},
    {"textArena", &gea_class_decl_f5_97::gea_present_textArena, &gea_class_decl_f5_97::gea_attributes_textArena},
    {"textArenaUsed", &gea_class_decl_f5_97::gea_present_textArenaUsed, &gea_class_decl_f5_97::gea_attributes_textArenaUsed},
  };
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("capacity", self.gea_present_capacity, self.gea_attributes_capacity)
      || visit("count", self.gea_present_count, self.gea_attributes_count)
      || visit("opcodes", self.gea_present_opcodes, self.gea_attributes_opcodes)
      || visit("x", self.gea_present_x, self.gea_attributes_x)
      || visit("y", self.gea_present_y, self.gea_attributes_y)
      || visit("w", self.gea_present_w, self.gea_attributes_w)
      || visit("h", self.gea_present_h, self.gea_attributes_h)
      || visit("p0", self.gea_present_p0, self.gea_attributes_p0)
      || visit("p1", self.gea_present_p1, self.gea_attributes_p1)
      || visit("p2", self.gea_present_p2, self.gea_attributes_p2)
      || visit("color", self.gea_present_color, self.gea_attributes_color)
      || visit("color2", self.gea_present_color2, self.gea_attributes_color2)
      || visit("textOffset", self.gea_present_textOffset, self.gea_attributes_textOffset)
      || visit("textLength", self.gea_present_textLength, self.gea_attributes_textLength)
      || visit("textArena", self.gea_present_textArena, self.gea_attributes_textArena)
      || visit("textArenaUsed", self.gea_present_textArenaUsed, self.gea_attributes_textArenaUsed);
  }
  bool gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
  }
  bool gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
  }
  void gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
  }
  void gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
  }
  bool gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
  }
  bool gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
  }
  void gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    gea::detail::appendNativeStringFieldKeys(*this, gea_stringFieldMetadata, gea_declared);
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
  }
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    gea::detail::appendNativeEnumerableStringFieldKeys(*this, gea_stringFieldMetadata, gea_out);
    return true;
  }
};
struct gea_class_decl_f6_55 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  long long count;
  gea::Ref<gea::TypedArray<int32_t>> types;
  gea::Ref<gea::TypedArray<int32_t>> idA;
  gea::Ref<gea::TypedArray<int32_t>> idB;
  gea::Ref<gea::TypedArray<int32_t>> idC;
  gea::Ref<gea::TypedArray<double>> valA;
  gea::Ref<gea::TypedArray<double>> valB;
  static inline bool gea_present_count = true;
  static inline bool gea_present_types = true;
  static inline bool gea_present_idA = true;
  static inline bool gea_present_idB = true;
  static inline bool gea_present_idC = true;
  static inline bool gea_present_valA = true;
  static inline bool gea_present_valB = true;
  static inline gea::NativeIndexAttributes gea_attributes_count;
  static inline gea::NativeIndexAttributes gea_attributes_types;
  static inline gea::NativeIndexAttributes gea_attributes_idA;
  static inline gea::NativeIndexAttributes gea_attributes_idB;
  static inline gea::NativeIndexAttributes gea_attributes_idC;
  static inline gea::NativeIndexAttributes gea_attributes_valA;
  static inline gea::NativeIndexAttributes gea_attributes_valB;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f6_55& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(count)>::supported || gea::detail::TraceEdges<decltype(types)>::supported || gea::detail::TraceEdges<decltype(idA)>::supported || gea::detail::TraceEdges<decltype(idB)>::supported || gea::detail::TraceEdges<decltype(idC)>::supported || gea::detail::TraceEdges<decltype(valA)>::supported || gea::detail::TraceEdges<decltype(valB)>::supported> {
    gea::detail::traceRefs(value.count, visitor);
    gea::detail::traceRefs(value.types, visitor);
    gea::detail::traceRefs(value.idA, visitor);
    gea::detail::traceRefs(value.idB, visitor);
    gea::detail::traceRefs(value.idC, visitor);
    gea::detail::traceRefs(value.valA, visitor);
    gea::detail::traceRefs(value.valB, visitor);
    return {};
  }
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("count", self.gea_present_count, self.gea_attributes_count)
      || visit("types", self.gea_present_types, self.gea_attributes_types)
      || visit("idA", self.gea_present_idA, self.gea_attributes_idA)
      || visit("idB", self.gea_present_idB, self.gea_attributes_idB)
      || visit("idC", self.gea_present_idC, self.gea_attributes_idC)
      || visit("valA", self.gea_present_valA, self.gea_attributes_valA)
      || visit("valB", self.gea_present_valB, self.gea_attributes_valB);
  }
  bool gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
  }
  bool gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
  }
  void gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
  }
  void gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
  }
  bool gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
  }
  bool gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
  }
  void gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    if (gea_present_count) gea_declared.push_back(gea::PropertyKey::string("count"));
    if (gea_present_types) gea_declared.push_back(gea::PropertyKey::string("types"));
    if (gea_present_idA) gea_declared.push_back(gea::PropertyKey::string("idA"));
    if (gea_present_idB) gea_declared.push_back(gea::PropertyKey::string("idB"));
    if (gea_present_idC) gea_declared.push_back(gea::PropertyKey::string("idC"));
    if (gea_present_valA) gea_declared.push_back(gea::PropertyKey::string("valA"));
    if (gea_present_valB) gea_declared.push_back(gea::PropertyKey::string("valB"));
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
  }
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    if (gea_present_count && gea_attributes_count.enumerable) gea_out.push_back("count");
    if (gea_present_types && gea_attributes_types.enumerable) gea_out.push_back("types");
    if (gea_present_idA && gea_attributes_idA.enumerable) gea_out.push_back("idA");
    if (gea_present_idB && gea_attributes_idB.enumerable) gea_out.push_back("idB");
    if (gea_present_idC && gea_attributes_idC.enumerable) gea_out.push_back("idC");
    if (gea_present_valA && gea_attributes_valA.enumerable) gea_out.push_back("valA");
    if (gea_present_valB && gea_attributes_valB.enumerable) gea_out.push_back("valB");
    return true;
  }
};
struct gea_class_decl_f8_357 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  gea::Ref<gea::TypedArray<int32_t>> modScratch;
  static inline bool gea_present_modScratch = true;
  static inline gea::NativeIndexAttributes gea_attributes_modScratch;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f8_357& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(modScratch)>::supported> {
    gea::detail::traceRefs(value.modScratch, visitor);
    return {};
  }
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("modScratch", self.gea_present_modScratch, self.gea_attributes_modScratch);
  }
  bool gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
  }
  bool gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
  }
  void gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
  }
  void gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
  }
  bool gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
  }
  bool gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
  }
  void gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    if (gea_present_modScratch) gea_declared.push_back(gea::PropertyKey::string("modScratch"));
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
  }
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    if (gea_present_modScratch && gea_attributes_modScratch.enumerable) gea_out.push_back("modScratch");
    return true;
  }
};
struct gea_record_type_403 final {
  gea::CallableObject<double()> morse_ui_create;
  gea::CallableObject<double(double)> morse_ui_destroy;
  gea::CallableObject<double(double, double, double, double)> morse_ui_pointer_down;
  gea::CallableObject<double(double, double, double, double)> morse_ui_pointer_move;
  gea::CallableObject<double(double)> morse_ui_pointer_up;
  gea::CallableObject<double(double)> morse_ui_pointer_cancel;
  gea::CallableObject<double(double, double, double, double)> morse_ui_wheel;
  gea::CallableObject<double(double, double, double)> morse_ui_set_host_param;
  gea::CallableObject<double(double, double, double)> morse_ui_set_knob;
  gea::CallableObject<double(double, double, double, double, double, double, double, double, double)> morse_ui_sync_step;
  gea::CallableObject<double(double, double)> morse_ui_set_playhead;
  gea::CallableObject<double(double, double, double, double, double, double, double, double, double, double, double)> morse_ui_update_telemetry;
  gea::CallableObject<double(double)> morse_ui_render;
  gea::CallableObject<double(double)> morse_ui_is_dirty;
  gea::CallableObject<double(double)> morse_ui_dirty_is_full;
  gea::CallableObject<double(double)> morse_ui_dirty_x;
  gea::CallableObject<double(double)> morse_ui_dirty_y;
  gea::CallableObject<double(double)> morse_ui_dirty_w;
  gea::CallableObject<double(double)> morse_ui_dirty_h;
  gea::CallableObject<double(double)> morse_ui_event_count;
  gea::CallableObject<double(double, double)> morse_ui_event_type;
  gea::CallableObject<double(double, double)> morse_ui_event_id_a;
  gea::CallableObject<double(double, double)> morse_ui_event_id_b;
  gea::CallableObject<double(double, double)> morse_ui_event_id_c;
  gea::CallableObject<double(double, double)> morse_ui_event_val_a;
  gea::CallableObject<double(double, double)> morse_ui_event_val_b;
  gea::CallableObject<double(double)> morse_ui_events_clear;
  gea::CallableObject<double(double)> morse_ui_cmd_count;
  gea::CallableObject<double(double, double)> morse_ui_cmd_opcode;
  gea::CallableObject<double(double, double)> morse_ui_cmd_x;
  gea::CallableObject<double(double, double)> morse_ui_cmd_y;
  gea::CallableObject<double(double, double)> morse_ui_cmd_w;
  gea::CallableObject<double(double, double)> morse_ui_cmd_h;
  gea::CallableObject<double(double, double)> morse_ui_cmd_p0;
  gea::CallableObject<double(double, double)> morse_ui_cmd_p1;
  gea::CallableObject<double(double, double)> morse_ui_cmd_color;
  gea::CallableObject<double(double, double)> morse_ui_cmd_color2;
  gea::CallableObject<double(double, double)> morse_ui_cmd_text_offset;
  gea::CallableObject<double(double, double)> morse_ui_cmd_text_length;
  gea::CallableObject<double(double)> morse_ui_text_arena_used;
  gea::CallableObject<double(double, double)> morse_ui_text_arena_char;
  gea::CallableObject<double(double, double)> morse_ui_get_knob;
  gea::CallableObject<double(double)> morse_ui_get_bank;
  gea::CallableObject<double(double)> morse_ui_get_chain;
  gea::CallableObject<double(double)> morse_ui_get_division;
  gea::CallableObject<double(double)> morse_ui_get_length;
  gea::CallableObject<double(double)> morse_ui_get_bypass;
  gea::CallableObject<double(double)> morse_ui_get_preset;
  gea::CallableObject<double(double, double)> morse_ui_get_step_mode;
  gea::CallableObject<double(double, double)> morse_ui_get_step_tie;
  gea::CallableObject<double(double, double)> morse_ui_get_step_staccato;
  gea::CallableObject<double(double, double)> morse_ui_get_step_enabled;
  gea::CallableObject<double(double, double)> morse_ui_get_step_ratchet;
  gea::CallableObject<double(double, double)> morse_ui_get_step_level;
  gea::CallableObject<double(double, double)> morse_ui_get_step_gate_override;
  static inline bool gea_present_morse_ui_create = true;
  static inline bool gea_present_morse_ui_destroy = true;
  static inline bool gea_present_morse_ui_pointer_down = true;
  static inline bool gea_present_morse_ui_pointer_move = true;
  static inline bool gea_present_morse_ui_pointer_up = true;
  static inline bool gea_present_morse_ui_pointer_cancel = true;
  static inline bool gea_present_morse_ui_wheel = true;
  static inline bool gea_present_morse_ui_set_host_param = true;
  static inline bool gea_present_morse_ui_set_knob = true;
  static inline bool gea_present_morse_ui_sync_step = true;
  static inline bool gea_present_morse_ui_set_playhead = true;
  static inline bool gea_present_morse_ui_update_telemetry = true;
  static inline bool gea_present_morse_ui_render = true;
  static inline bool gea_present_morse_ui_is_dirty = true;
  static inline bool gea_present_morse_ui_dirty_is_full = true;
  static inline bool gea_present_morse_ui_dirty_x = true;
  static inline bool gea_present_morse_ui_dirty_y = true;
  static inline bool gea_present_morse_ui_dirty_w = true;
  static inline bool gea_present_morse_ui_dirty_h = true;
  static inline bool gea_present_morse_ui_event_count = true;
  static inline bool gea_present_morse_ui_event_type = true;
  static inline bool gea_present_morse_ui_event_id_a = true;
  static inline bool gea_present_morse_ui_event_id_b = true;
  static inline bool gea_present_morse_ui_event_id_c = true;
  static inline bool gea_present_morse_ui_event_val_a = true;
  static inline bool gea_present_morse_ui_event_val_b = true;
  static inline bool gea_present_morse_ui_events_clear = true;
  static inline bool gea_present_morse_ui_cmd_count = true;
  static inline bool gea_present_morse_ui_cmd_opcode = true;
  static inline bool gea_present_morse_ui_cmd_x = true;
  static inline bool gea_present_morse_ui_cmd_y = true;
  static inline bool gea_present_morse_ui_cmd_w = true;
  static inline bool gea_present_morse_ui_cmd_h = true;
  static inline bool gea_present_morse_ui_cmd_p0 = true;
  static inline bool gea_present_morse_ui_cmd_p1 = true;
  static inline bool gea_present_morse_ui_cmd_color = true;
  static inline bool gea_present_morse_ui_cmd_color2 = true;
  static inline bool gea_present_morse_ui_cmd_text_offset = true;
  static inline bool gea_present_morse_ui_cmd_text_length = true;
  static inline bool gea_present_morse_ui_text_arena_used = true;
  static inline bool gea_present_morse_ui_text_arena_char = true;
  static inline bool gea_present_morse_ui_get_knob = true;
  static inline bool gea_present_morse_ui_get_bank = true;
  static inline bool gea_present_morse_ui_get_chain = true;
  static inline bool gea_present_morse_ui_get_division = true;
  static inline bool gea_present_morse_ui_get_length = true;
  static inline bool gea_present_morse_ui_get_bypass = true;
  static inline bool gea_present_morse_ui_get_preset = true;
  static inline bool gea_present_morse_ui_get_step_mode = true;
  static inline bool gea_present_morse_ui_get_step_tie = true;
  static inline bool gea_present_morse_ui_get_step_staccato = true;
  static inline bool gea_present_morse_ui_get_step_enabled = true;
  static inline bool gea_present_morse_ui_get_step_ratchet = true;
  static inline bool gea_present_morse_ui_get_step_level = true;
  static inline bool gea_present_morse_ui_get_step_gate_override = true;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_create;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_destroy;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_pointer_down;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_pointer_move;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_pointer_up;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_pointer_cancel;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_wheel;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_set_host_param;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_set_knob;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_sync_step;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_set_playhead;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_update_telemetry;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_render;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_is_dirty;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_dirty_is_full;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_dirty_x;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_dirty_y;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_dirty_w;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_dirty_h;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_event_count;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_event_type;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_event_id_a;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_event_id_b;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_event_id_c;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_event_val_a;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_event_val_b;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_events_clear;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_count;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_opcode;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_x;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_y;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_w;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_h;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_p0;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_p1;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_color;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_color2;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_text_offset;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_text_length;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_text_arena_used;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_text_arena_char;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_knob;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_bank;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_chain;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_division;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_length;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_bypass;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_preset;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_mode;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_tie;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_staccato;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_enabled;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_ratchet;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_level;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_gate_override;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_record_type_403& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(morse_ui_create)>::supported || gea::detail::TraceEdges<decltype(morse_ui_destroy)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_down)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_move)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_up)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_cancel)>::supported || gea::detail::TraceEdges<decltype(morse_ui_wheel)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_host_param)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_knob)>::supported || gea::detail::TraceEdges<decltype(morse_ui_sync_step)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_playhead)>::supported || gea::detail::TraceEdges<decltype(morse_ui_update_telemetry)>::supported || gea::detail::TraceEdges<decltype(morse_ui_render)>::supported || gea::detail::TraceEdges<decltype(morse_ui_is_dirty)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_is_full)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_x)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_y)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_w)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_h)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_count)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_type)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_id_a)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_id_b)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_id_c)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_val_a)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_val_b)>::supported || gea::detail::TraceEdges<decltype(morse_ui_events_clear)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_count)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_opcode)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_x)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_y)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_w)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_h)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_p0)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_p1)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_color)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_color2)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_text_offset)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_text_length)>::supported || gea::detail::TraceEdges<decltype(morse_ui_text_arena_used)>::supported || gea::detail::TraceEdges<decltype(morse_ui_text_arena_char)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_knob)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_bank)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_chain)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_division)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_length)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_bypass)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_preset)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_mode)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_tie)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_staccato)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_enabled)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_ratchet)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_level)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_gate_override)>::supported> {
    gea::detail::traceRefs(value.morse_ui_create, visitor);
    gea::detail::traceRefs(value.morse_ui_destroy, visitor);
    gea::detail::traceRefs(value.morse_ui_pointer_down, visitor);
    gea::detail::traceRefs(value.morse_ui_pointer_move, visitor);
    gea::detail::traceRefs(value.morse_ui_pointer_up, visitor);
    gea::detail::traceRefs(value.morse_ui_pointer_cancel, visitor);
    gea::detail::traceRefs(value.morse_ui_wheel, visitor);
    gea::detail::traceRefs(value.morse_ui_set_host_param, visitor);
    gea::detail::traceRefs(value.morse_ui_set_knob, visitor);
    gea::detail::traceRefs(value.morse_ui_sync_step, visitor);
    gea::detail::traceRefs(value.morse_ui_set_playhead, visitor);
    gea::detail::traceRefs(value.morse_ui_update_telemetry, visitor);
    gea::detail::traceRefs(value.morse_ui_render, visitor);
    gea::detail::traceRefs(value.morse_ui_is_dirty, visitor);
    gea::detail::traceRefs(value.morse_ui_dirty_is_full, visitor);
    gea::detail::traceRefs(value.morse_ui_dirty_x, visitor);
    gea::detail::traceRefs(value.morse_ui_dirty_y, visitor);
    gea::detail::traceRefs(value.morse_ui_dirty_w, visitor);
    gea::detail::traceRefs(value.morse_ui_dirty_h, visitor);
    gea::detail::traceRefs(value.morse_ui_event_count, visitor);
    gea::detail::traceRefs(value.morse_ui_event_type, visitor);
    gea::detail::traceRefs(value.morse_ui_event_id_a, visitor);
    gea::detail::traceRefs(value.morse_ui_event_id_b, visitor);
    gea::detail::traceRefs(value.morse_ui_event_id_c, visitor);
    gea::detail::traceRefs(value.morse_ui_event_val_a, visitor);
    gea::detail::traceRefs(value.morse_ui_event_val_b, visitor);
    gea::detail::traceRefs(value.morse_ui_events_clear, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_count, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_opcode, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_x, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_y, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_w, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_h, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_p0, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_p1, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_color, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_color2, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_text_offset, visitor);
    gea::detail::traceRefs(value.morse_ui_cmd_text_length, visitor);
    gea::detail::traceRefs(value.morse_ui_text_arena_used, visitor);
    gea::detail::traceRefs(value.morse_ui_text_arena_char, visitor);
    gea::detail::traceRefs(value.morse_ui_get_knob, visitor);
    gea::detail::traceRefs(value.morse_ui_get_bank, visitor);
    gea::detail::traceRefs(value.morse_ui_get_chain, visitor);
    gea::detail::traceRefs(value.morse_ui_get_division, visitor);
    gea::detail::traceRefs(value.morse_ui_get_length, visitor);
    gea::detail::traceRefs(value.morse_ui_get_bypass, visitor);
    gea::detail::traceRefs(value.morse_ui_get_preset, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_mode, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_tie, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_staccato, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_enabled, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_ratchet, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_level, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_gate_override, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_record_type_403> gea_stringFieldMetadata[] = {
    {"morse_ui_create", &gea_record_type_403::gea_present_morse_ui_create, &gea_record_type_403::gea_attributes_morse_ui_create},
    {"morse_ui_destroy", &gea_record_type_403::gea_present_morse_ui_destroy, &gea_record_type_403::gea_attributes_morse_ui_destroy},
    {"morse_ui_pointer_down", &gea_record_type_403::gea_present_morse_ui_pointer_down, &gea_record_type_403::gea_attributes_morse_ui_pointer_down},
    {"morse_ui_pointer_move", &gea_record_type_403::gea_present_morse_ui_pointer_move, &gea_record_type_403::gea_attributes_morse_ui_pointer_move},
    {"morse_ui_pointer_up", &gea_record_type_403::gea_present_morse_ui_pointer_up, &gea_record_type_403::gea_attributes_morse_ui_pointer_up},
    {"morse_ui_pointer_cancel", &gea_record_type_403::gea_present_morse_ui_pointer_cancel, &gea_record_type_403::gea_attributes_morse_ui_pointer_cancel},
    {"morse_ui_wheel", &gea_record_type_403::gea_present_morse_ui_wheel, &gea_record_type_403::gea_attributes_morse_ui_wheel},
    {"morse_ui_set_host_param", &gea_record_type_403::gea_present_morse_ui_set_host_param, &gea_record_type_403::gea_attributes_morse_ui_set_host_param},
    {"morse_ui_set_knob", &gea_record_type_403::gea_present_morse_ui_set_knob, &gea_record_type_403::gea_attributes_morse_ui_set_knob},
    {"morse_ui_sync_step", &gea_record_type_403::gea_present_morse_ui_sync_step, &gea_record_type_403::gea_attributes_morse_ui_sync_step},
    {"morse_ui_set_playhead", &gea_record_type_403::gea_present_morse_ui_set_playhead, &gea_record_type_403::gea_attributes_morse_ui_set_playhead},
    {"morse_ui_update_telemetry", &gea_record_type_403::gea_present_morse_ui_update_telemetry, &gea_record_type_403::gea_attributes_morse_ui_update_telemetry},
    {"morse_ui_render", &gea_record_type_403::gea_present_morse_ui_render, &gea_record_type_403::gea_attributes_morse_ui_render},
    {"morse_ui_is_dirty", &gea_record_type_403::gea_present_morse_ui_is_dirty, &gea_record_type_403::gea_attributes_morse_ui_is_dirty},
    {"morse_ui_dirty_is_full", &gea_record_type_403::gea_present_morse_ui_dirty_is_full, &gea_record_type_403::gea_attributes_morse_ui_dirty_is_full},
    {"morse_ui_dirty_x", &gea_record_type_403::gea_present_morse_ui_dirty_x, &gea_record_type_403::gea_attributes_morse_ui_dirty_x},
    {"morse_ui_dirty_y", &gea_record_type_403::gea_present_morse_ui_dirty_y, &gea_record_type_403::gea_attributes_morse_ui_dirty_y},
    {"morse_ui_dirty_w", &gea_record_type_403::gea_present_morse_ui_dirty_w, &gea_record_type_403::gea_attributes_morse_ui_dirty_w},
    {"morse_ui_dirty_h", &gea_record_type_403::gea_present_morse_ui_dirty_h, &gea_record_type_403::gea_attributes_morse_ui_dirty_h},
    {"morse_ui_event_count", &gea_record_type_403::gea_present_morse_ui_event_count, &gea_record_type_403::gea_attributes_morse_ui_event_count},
    {"morse_ui_event_type", &gea_record_type_403::gea_present_morse_ui_event_type, &gea_record_type_403::gea_attributes_morse_ui_event_type},
    {"morse_ui_event_id_a", &gea_record_type_403::gea_present_morse_ui_event_id_a, &gea_record_type_403::gea_attributes_morse_ui_event_id_a},
    {"morse_ui_event_id_b", &gea_record_type_403::gea_present_morse_ui_event_id_b, &gea_record_type_403::gea_attributes_morse_ui_event_id_b},
    {"morse_ui_event_id_c", &gea_record_type_403::gea_present_morse_ui_event_id_c, &gea_record_type_403::gea_attributes_morse_ui_event_id_c},
    {"morse_ui_event_val_a", &gea_record_type_403::gea_present_morse_ui_event_val_a, &gea_record_type_403::gea_attributes_morse_ui_event_val_a},
    {"morse_ui_event_val_b", &gea_record_type_403::gea_present_morse_ui_event_val_b, &gea_record_type_403::gea_attributes_morse_ui_event_val_b},
    {"morse_ui_events_clear", &gea_record_type_403::gea_present_morse_ui_events_clear, &gea_record_type_403::gea_attributes_morse_ui_events_clear},
    {"morse_ui_cmd_count", &gea_record_type_403::gea_present_morse_ui_cmd_count, &gea_record_type_403::gea_attributes_morse_ui_cmd_count},
    {"morse_ui_cmd_opcode", &gea_record_type_403::gea_present_morse_ui_cmd_opcode, &gea_record_type_403::gea_attributes_morse_ui_cmd_opcode},
    {"morse_ui_cmd_x", &gea_record_type_403::gea_present_morse_ui_cmd_x, &gea_record_type_403::gea_attributes_morse_ui_cmd_x},
    {"morse_ui_cmd_y", &gea_record_type_403::gea_present_morse_ui_cmd_y, &gea_record_type_403::gea_attributes_morse_ui_cmd_y},
    {"morse_ui_cmd_w", &gea_record_type_403::gea_present_morse_ui_cmd_w, &gea_record_type_403::gea_attributes_morse_ui_cmd_w},
    {"morse_ui_cmd_h", &gea_record_type_403::gea_present_morse_ui_cmd_h, &gea_record_type_403::gea_attributes_morse_ui_cmd_h},
    {"morse_ui_cmd_p0", &gea_record_type_403::gea_present_morse_ui_cmd_p0, &gea_record_type_403::gea_attributes_morse_ui_cmd_p0},
    {"morse_ui_cmd_p1", &gea_record_type_403::gea_present_morse_ui_cmd_p1, &gea_record_type_403::gea_attributes_morse_ui_cmd_p1},
    {"morse_ui_cmd_color", &gea_record_type_403::gea_present_morse_ui_cmd_color, &gea_record_type_403::gea_attributes_morse_ui_cmd_color},
    {"morse_ui_cmd_color2", &gea_record_type_403::gea_present_morse_ui_cmd_color2, &gea_record_type_403::gea_attributes_morse_ui_cmd_color2},
    {"morse_ui_cmd_text_offset", &gea_record_type_403::gea_present_morse_ui_cmd_text_offset, &gea_record_type_403::gea_attributes_morse_ui_cmd_text_offset},
    {"morse_ui_cmd_text_length", &gea_record_type_403::gea_present_morse_ui_cmd_text_length, &gea_record_type_403::gea_attributes_morse_ui_cmd_text_length},
    {"morse_ui_text_arena_used", &gea_record_type_403::gea_present_morse_ui_text_arena_used, &gea_record_type_403::gea_attributes_morse_ui_text_arena_used},
    {"morse_ui_text_arena_char", &gea_record_type_403::gea_present_morse_ui_text_arena_char, &gea_record_type_403::gea_attributes_morse_ui_text_arena_char},
    {"morse_ui_get_knob", &gea_record_type_403::gea_present_morse_ui_get_knob, &gea_record_type_403::gea_attributes_morse_ui_get_knob},
    {"morse_ui_get_bank", &gea_record_type_403::gea_present_morse_ui_get_bank, &gea_record_type_403::gea_attributes_morse_ui_get_bank},
    {"morse_ui_get_chain", &gea_record_type_403::gea_present_morse_ui_get_chain, &gea_record_type_403::gea_attributes_morse_ui_get_chain},
    {"morse_ui_get_division", &gea_record_type_403::gea_present_morse_ui_get_division, &gea_record_type_403::gea_attributes_morse_ui_get_division},
    {"morse_ui_get_length", &gea_record_type_403::gea_present_morse_ui_get_length, &gea_record_type_403::gea_attributes_morse_ui_get_length},
    {"morse_ui_get_bypass", &gea_record_type_403::gea_present_morse_ui_get_bypass, &gea_record_type_403::gea_attributes_morse_ui_get_bypass},
    {"morse_ui_get_preset", &gea_record_type_403::gea_present_morse_ui_get_preset, &gea_record_type_403::gea_attributes_morse_ui_get_preset},
    {"morse_ui_get_step_mode", &gea_record_type_403::gea_present_morse_ui_get_step_mode, &gea_record_type_403::gea_attributes_morse_ui_get_step_mode},
    {"morse_ui_get_step_tie", &gea_record_type_403::gea_present_morse_ui_get_step_tie, &gea_record_type_403::gea_attributes_morse_ui_get_step_tie},
    {"morse_ui_get_step_staccato", &gea_record_type_403::gea_present_morse_ui_get_step_staccato, &gea_record_type_403::gea_attributes_morse_ui_get_step_staccato},
    {"morse_ui_get_step_enabled", &gea_record_type_403::gea_present_morse_ui_get_step_enabled, &gea_record_type_403::gea_attributes_morse_ui_get_step_enabled},
    {"morse_ui_get_step_ratchet", &gea_record_type_403::gea_present_morse_ui_get_step_ratchet, &gea_record_type_403::gea_attributes_morse_ui_get_step_ratchet},
    {"morse_ui_get_step_level", &gea_record_type_403::gea_present_morse_ui_get_step_level, &gea_record_type_403::gea_attributes_morse_ui_get_step_level},
    {"morse_ui_get_step_gate_override", &gea_record_type_403::gea_present_morse_ui_get_step_gate_override, &gea_record_type_403::gea_attributes_morse_ui_get_step_gate_override},
  };
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("morse_ui_create", self.gea_present_morse_ui_create, self.gea_attributes_morse_ui_create)
      || visit("morse_ui_destroy", self.gea_present_morse_ui_destroy, self.gea_attributes_morse_ui_destroy)
      || visit("morse_ui_pointer_down", self.gea_present_morse_ui_pointer_down, self.gea_attributes_morse_ui_pointer_down)
      || visit("morse_ui_pointer_move", self.gea_present_morse_ui_pointer_move, self.gea_attributes_morse_ui_pointer_move)
      || visit("morse_ui_pointer_up", self.gea_present_morse_ui_pointer_up, self.gea_attributes_morse_ui_pointer_up)
      || visit("morse_ui_pointer_cancel", self.gea_present_morse_ui_pointer_cancel, self.gea_attributes_morse_ui_pointer_cancel)
      || visit("morse_ui_wheel", self.gea_present_morse_ui_wheel, self.gea_attributes_morse_ui_wheel)
      || visit("morse_ui_set_host_param", self.gea_present_morse_ui_set_host_param, self.gea_attributes_morse_ui_set_host_param)
      || visit("morse_ui_set_knob", self.gea_present_morse_ui_set_knob, self.gea_attributes_morse_ui_set_knob)
      || visit("morse_ui_sync_step", self.gea_present_morse_ui_sync_step, self.gea_attributes_morse_ui_sync_step)
      || visit("morse_ui_set_playhead", self.gea_present_morse_ui_set_playhead, self.gea_attributes_morse_ui_set_playhead)
      || visit("morse_ui_update_telemetry", self.gea_present_morse_ui_update_telemetry, self.gea_attributes_morse_ui_update_telemetry)
      || visit("morse_ui_render", self.gea_present_morse_ui_render, self.gea_attributes_morse_ui_render)
      || visit("morse_ui_is_dirty", self.gea_present_morse_ui_is_dirty, self.gea_attributes_morse_ui_is_dirty)
      || visit("morse_ui_dirty_is_full", self.gea_present_morse_ui_dirty_is_full, self.gea_attributes_morse_ui_dirty_is_full)
      || visit("morse_ui_dirty_x", self.gea_present_morse_ui_dirty_x, self.gea_attributes_morse_ui_dirty_x)
      || visit("morse_ui_dirty_y", self.gea_present_morse_ui_dirty_y, self.gea_attributes_morse_ui_dirty_y)
      || visit("morse_ui_dirty_w", self.gea_present_morse_ui_dirty_w, self.gea_attributes_morse_ui_dirty_w)
      || visit("morse_ui_dirty_h", self.gea_present_morse_ui_dirty_h, self.gea_attributes_morse_ui_dirty_h)
      || visit("morse_ui_event_count", self.gea_present_morse_ui_event_count, self.gea_attributes_morse_ui_event_count)
      || visit("morse_ui_event_type", self.gea_present_morse_ui_event_type, self.gea_attributes_morse_ui_event_type)
      || visit("morse_ui_event_id_a", self.gea_present_morse_ui_event_id_a, self.gea_attributes_morse_ui_event_id_a)
      || visit("morse_ui_event_id_b", self.gea_present_morse_ui_event_id_b, self.gea_attributes_morse_ui_event_id_b)
      || visit("morse_ui_event_id_c", self.gea_present_morse_ui_event_id_c, self.gea_attributes_morse_ui_event_id_c)
      || visit("morse_ui_event_val_a", self.gea_present_morse_ui_event_val_a, self.gea_attributes_morse_ui_event_val_a)
      || visit("morse_ui_event_val_b", self.gea_present_morse_ui_event_val_b, self.gea_attributes_morse_ui_event_val_b)
      || visit("morse_ui_events_clear", self.gea_present_morse_ui_events_clear, self.gea_attributes_morse_ui_events_clear)
      || visit("morse_ui_cmd_count", self.gea_present_morse_ui_cmd_count, self.gea_attributes_morse_ui_cmd_count)
      || visit("morse_ui_cmd_opcode", self.gea_present_morse_ui_cmd_opcode, self.gea_attributes_morse_ui_cmd_opcode)
      || visit("morse_ui_cmd_x", self.gea_present_morse_ui_cmd_x, self.gea_attributes_morse_ui_cmd_x)
      || visit("morse_ui_cmd_y", self.gea_present_morse_ui_cmd_y, self.gea_attributes_morse_ui_cmd_y)
      || visit("morse_ui_cmd_w", self.gea_present_morse_ui_cmd_w, self.gea_attributes_morse_ui_cmd_w)
      || visit("morse_ui_cmd_h", self.gea_present_morse_ui_cmd_h, self.gea_attributes_morse_ui_cmd_h)
      || visit("morse_ui_cmd_p0", self.gea_present_morse_ui_cmd_p0, self.gea_attributes_morse_ui_cmd_p0)
      || visit("morse_ui_cmd_p1", self.gea_present_morse_ui_cmd_p1, self.gea_attributes_morse_ui_cmd_p1)
      || visit("morse_ui_cmd_color", self.gea_present_morse_ui_cmd_color, self.gea_attributes_morse_ui_cmd_color)
      || visit("morse_ui_cmd_color2", self.gea_present_morse_ui_cmd_color2, self.gea_attributes_morse_ui_cmd_color2)
      || visit("morse_ui_cmd_text_offset", self.gea_present_morse_ui_cmd_text_offset, self.gea_attributes_morse_ui_cmd_text_offset)
      || visit("morse_ui_cmd_text_length", self.gea_present_morse_ui_cmd_text_length, self.gea_attributes_morse_ui_cmd_text_length)
      || visit("morse_ui_text_arena_used", self.gea_present_morse_ui_text_arena_used, self.gea_attributes_morse_ui_text_arena_used)
      || visit("morse_ui_text_arena_char", self.gea_present_morse_ui_text_arena_char, self.gea_attributes_morse_ui_text_arena_char)
      || visit("morse_ui_get_knob", self.gea_present_morse_ui_get_knob, self.gea_attributes_morse_ui_get_knob)
      || visit("morse_ui_get_bank", self.gea_present_morse_ui_get_bank, self.gea_attributes_morse_ui_get_bank)
      || visit("morse_ui_get_chain", self.gea_present_morse_ui_get_chain, self.gea_attributes_morse_ui_get_chain)
      || visit("morse_ui_get_division", self.gea_present_morse_ui_get_division, self.gea_attributes_morse_ui_get_division)
      || visit("morse_ui_get_length", self.gea_present_morse_ui_get_length, self.gea_attributes_morse_ui_get_length)
      || visit("morse_ui_get_bypass", self.gea_present_morse_ui_get_bypass, self.gea_attributes_morse_ui_get_bypass)
      || visit("morse_ui_get_preset", self.gea_present_morse_ui_get_preset, self.gea_attributes_morse_ui_get_preset)
      || visit("morse_ui_get_step_mode", self.gea_present_morse_ui_get_step_mode, self.gea_attributes_morse_ui_get_step_mode)
      || visit("morse_ui_get_step_tie", self.gea_present_morse_ui_get_step_tie, self.gea_attributes_morse_ui_get_step_tie)
      || visit("morse_ui_get_step_staccato", self.gea_present_morse_ui_get_step_staccato, self.gea_attributes_morse_ui_get_step_staccato)
      || visit("morse_ui_get_step_enabled", self.gea_present_morse_ui_get_step_enabled, self.gea_attributes_morse_ui_get_step_enabled)
      || visit("morse_ui_get_step_ratchet", self.gea_present_morse_ui_get_step_ratchet, self.gea_attributes_morse_ui_get_step_ratchet)
      || visit("morse_ui_get_step_level", self.gea_present_morse_ui_get_step_level, self.gea_attributes_morse_ui_get_step_level)
      || visit("morse_ui_get_step_gate_override", self.gea_present_morse_ui_get_step_gate_override, self.gea_attributes_morse_ui_get_step_gate_override);
  }
  bool gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
  }
  bool gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
  }
  void gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
  }
  void gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
  }
  bool gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
  }
  bool gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
  }
  void gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    gea::detail::appendNativeStringFieldKeys(*this, gea_stringFieldMetadata, gea_declared);
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
  }
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    gea::detail::appendNativeEnumerableStringFieldKeys(*this, gea_stringFieldMetadata, gea_out);
    return true;
  }
  gea::detail::InlineKeyOrder gea_keyOrder{};
};
gea::CallableObject<std::string(double)> gea_global_decl_f0_339;
gea::ConstructorObject<gea::Ref<gea_class_decl_f0_390>()> gea_global_decl_f0_390;
double gea_global_decl_f1_10;
gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)> gea_global_decl_f1_1042;
gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)> gea_global_decl_f1_1179;
gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)> gea_global_decl_f1_129;
double gea_global_decl_f1_16;
long long gea_global_decl_f1_22;
double gea_global_decl_f1_28;
double gea_global_decl_f1_34;
gea::CallableObject<double(double)> gea_global_decl_f1_37;
long long gea_global_decl_f1_4;
gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)> gea_global_decl_f1_437;
gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)> gea_global_decl_f1_628;
gea::CallableObject<double(gea::Ref<gea::TypedArray<int32_t>>, double, double)> gea_global_decl_f1_72;
gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)> gea_global_decl_f1_798;
gea::Ref<gea_class_decl_f10_31> gea_global_decl_f10_2702;
gea::Ref<gea_record_type_403> gea_global_decl_f10_2709;
long long gea_global_decl_f10_28;
gea::ConstructorObject<gea::Ref<gea_class_decl_f10_31>()> gea_global_decl_f10_31;
gea::Ref<gea::TypedArray<uint8_t>> gea_global_decl_f10_3657;
long long gea_global_decl_f12_10;
long long gea_global_decl_f12_100;
long long gea_global_decl_f12_106;
long long gea_global_decl_f12_112;
long long gea_global_decl_f12_118;
long long gea_global_decl_f12_124;
long long gea_global_decl_f12_130;
long long gea_global_decl_f12_136;
long long gea_global_decl_f12_142;
long long gea_global_decl_f12_148;
long long gea_global_decl_f12_154;
long long gea_global_decl_f12_16;
long long gea_global_decl_f12_160;
long long gea_global_decl_f12_166;
long long gea_global_decl_f12_22;
long long gea_global_decl_f12_28;
long long gea_global_decl_f12_34;
long long gea_global_decl_f12_4;
long long gea_global_decl_f12_40;
long long gea_global_decl_f12_46;
long long gea_global_decl_f12_52;
long long gea_global_decl_f12_58;
long long gea_global_decl_f12_64;
long long gea_global_decl_f12_70;
long long gea_global_decl_f12_76;
long long gea_global_decl_f12_82;
long long gea_global_decl_f12_88;
long long gea_global_decl_f12_94;
long long gea_global_decl_f2_112;
long long gea_global_decl_f2_118;
long long gea_global_decl_f2_124;
long long gea_global_decl_f2_130;
long long gea_global_decl_f2_142;
long long gea_global_decl_f2_154;
long long gea_global_decl_f2_160;
long long gea_global_decl_f2_166;
long long gea_global_decl_f2_172;
long long gea_global_decl_f2_178;
long long gea_global_decl_f2_184;
long long gea_global_decl_f2_190;
long long gea_global_decl_f2_196;
long long gea_global_decl_f2_202;
long long gea_global_decl_f2_208;
long long gea_global_decl_f2_214;
long long gea_global_decl_f2_220;
long long gea_global_decl_f2_226;
long long gea_global_decl_f2_232;
long long gea_global_decl_f2_238;
double gea_global_decl_f2_244;
double gea_global_decl_f2_250;
double gea_global_decl_f2_256;
gea::CallableObject<std::string(double)> gea_global_decl_f2_259;
gea::CallableObject<std::string(double)> gea_global_decl_f2_367;
gea::CallableObject<std::string(double)> gea_global_decl_f2_419;
gea::CallableObject<std::string(double)> gea_global_decl_f2_457;
gea::CallableObject<std::string(double)> gea_global_decl_f2_495;
long long gea_global_decl_f2_64;
gea::ConstructorObject<gea::Ref<gea_class_decl_f2_654>()> gea_global_decl_f2_654;
long long gea_global_decl_f2_70;
long long gea_global_decl_f2_76;
long long gea_global_decl_f2_82;
long long gea_global_decl_f2_88;
long long gea_global_decl_f2_94;
gea::CallableObject<bool(double, double, double, double, double)> gea_global_decl_f4_122;
gea::CallableObject<double(double)> gea_global_decl_f4_16;
gea::ConstructorObject<gea::Ref<gea_class_decl_f4_175>()> gea_global_decl_f4_175;
gea::CallableObject<double(double, double, double)> gea_global_decl_f4_40;
gea::CallableObject<bool(double, double, double, double, double, double)> gea_global_decl_f4_70;
long long gea_global_decl_f5_10;
long long gea_global_decl_f5_22;
long long gea_global_decl_f5_28;
long long gea_global_decl_f5_34;
long long gea_global_decl_f5_4;
long long gea_global_decl_f5_40;
long long gea_global_decl_f5_46;
long long gea_global_decl_f5_52;
long long gea_global_decl_f5_58;
long long gea_global_decl_f5_64;
long long gea_global_decl_f5_70;
long long gea_global_decl_f5_76;
long long gea_global_decl_f5_82;
long long gea_global_decl_f5_88;
long long gea_global_decl_f5_94;
gea::ConstructorObject<gea::Ref<gea_class_decl_f5_97>()> gea_global_decl_f5_97;
long long gea_global_decl_f6_10;
long long gea_global_decl_f6_16;
long long gea_global_decl_f6_22;
long long gea_global_decl_f6_28;
long long gea_global_decl_f6_34;
long long gea_global_decl_f6_40;
long long gea_global_decl_f6_46;
long long gea_global_decl_f6_52;
gea::ConstructorObject<gea::Ref<gea_class_decl_f6_55>()> gea_global_decl_f6_55;
double gea_global_decl_f7_12;
gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double, std::string, std::string, double, double, double, double, double, double, bool)> gea_global_decl_f7_182;
double gea_global_decl_f7_23;
gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double, double, double, double)> gea_global_decl_f7_31;
gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double, std::string, double, double, double, gea::Optional<double>, gea::Optional<double>, gea::Optional<double>)> gea_global_decl_f7_84;
long long gea_global_decl_f8_297;
long long gea_global_decl_f8_302;
long long gea_global_decl_f8_307;
long long gea_global_decl_f8_312;
long long gea_global_decl_f8_317;
gea::CallableObject<double(double)> gea_global_decl_f8_320;
gea::ConstructorObject<gea::Ref<gea_class_decl_f8_357>()> gea_global_decl_f8_357;
long long gea_global_decl_f9_105;
long long gea_global_decl_f9_111;
long long gea_global_decl_f9_117;
long long gea_global_decl_f9_123;
long long gea_global_decl_f9_129;
long long gea_global_decl_f9_135;
long long gea_global_decl_f9_141;
long long gea_global_decl_f9_147;
long long gea_global_decl_f9_15;
long long gea_global_decl_f9_153;
long long gea_global_decl_f9_159;
long long gea_global_decl_f9_165;
long long gea_global_decl_f9_171;
long long gea_global_decl_f9_177;
long long gea_global_decl_f9_183;
long long gea_global_decl_f9_189;
long long gea_global_decl_f9_195;
long long gea_global_decl_f9_201;
long long gea_global_decl_f9_207;
long long gea_global_decl_f9_213;
long long gea_global_decl_f9_219;
long long gea_global_decl_f9_225;
long long gea_global_decl_f9_231;
long long gea_global_decl_f9_237;
long long gea_global_decl_f9_243;
long long gea_global_decl_f9_249;
long long gea_global_decl_f9_255;
long long gea_global_decl_f9_261;
long long gea_global_decl_f9_267;
long long gea_global_decl_f9_273;
long long gea_global_decl_f9_279;
long long gea_global_decl_f9_285;
long long gea_global_decl_f9_291;
long long gea_global_decl_f9_297;
long long gea_global_decl_f9_303;
long long gea_global_decl_f9_309;
long long gea_global_decl_f9_315;
long long gea_global_decl_f9_321;
long long gea_global_decl_f9_327;
long long gea_global_decl_f9_333;
long long gea_global_decl_f9_339;
long long gea_global_decl_f9_345;
long long gea_global_decl_f9_351;
long long gea_global_decl_f9_357;
long long gea_global_decl_f9_363;
long long gea_global_decl_f9_369;
long long gea_global_decl_f9_375;
long long gea_global_decl_f9_381;
long long gea_global_decl_f9_387;
long long gea_global_decl_f9_393;
long long gea_global_decl_f9_399;
long long gea_global_decl_f9_405;
long long gea_global_decl_f9_411;
long long gea_global_decl_f9_417;
long long gea_global_decl_f9_423;
long long gea_global_decl_f9_429;
long long gea_global_decl_f9_435;
long long gea_global_decl_f9_441;
long long gea_global_decl_f9_447;
long long gea_global_decl_f9_45;
long long gea_global_decl_f9_453;
long long gea_global_decl_f9_459;
long long gea_global_decl_f9_465;
long long gea_global_decl_f9_471;
long long gea_global_decl_f9_477;
long long gea_global_decl_f9_483;
long long gea_global_decl_f9_489;
long long gea_global_decl_f9_495;
long long gea_global_decl_f9_501;
long long gea_global_decl_f9_507;
long long gea_global_decl_f9_51;
long long gea_global_decl_f9_513;
long long gea_global_decl_f9_519;
long long gea_global_decl_f9_525;
long long gea_global_decl_f9_531;
long long gea_global_decl_f9_537;
long long gea_global_decl_f9_543;
long long gea_global_decl_f9_549;
long long gea_global_decl_f9_555;
long long gea_global_decl_f9_561;
long long gea_global_decl_f9_567;
long long gea_global_decl_f9_57;
long long gea_global_decl_f9_573;
long long gea_global_decl_f9_579;
long long gea_global_decl_f9_585;
long long gea_global_decl_f9_591;
long long gea_global_decl_f9_597;
long long gea_global_decl_f9_603;
long long gea_global_decl_f9_609;
long long gea_global_decl_f9_615;
long long gea_global_decl_f9_621;
long long gea_global_decl_f9_627;
long long gea_global_decl_f9_63;
long long gea_global_decl_f9_633;
long long gea_global_decl_f9_639;
long long gea_global_decl_f9_645;
long long gea_global_decl_f9_651;
double gea_global_decl_f9_657;
long long gea_global_decl_f9_663;
double gea_global_decl_f9_669;
long long gea_global_decl_f9_675;
double gea_global_decl_f9_681;
long long gea_global_decl_f9_69;
long long gea_global_decl_f9_693;
long long gea_global_decl_f9_699;
long long gea_global_decl_f9_705;
long long gea_global_decl_f9_711;
long long gea_global_decl_f9_717;
long long gea_global_decl_f9_723;
long long gea_global_decl_f9_729;
long long gea_global_decl_f9_735;
long long gea_global_decl_f9_747;
long long gea_global_decl_f9_75;
long long gea_global_decl_f9_753;
long long gea_global_decl_f9_759;
long long gea_global_decl_f9_765;
long long gea_global_decl_f9_771;
long long gea_global_decl_f9_777;
long long gea_global_decl_f9_783;
long long gea_global_decl_f9_789;
long long gea_global_decl_f9_795;
long long gea_global_decl_f9_801;
long long gea_global_decl_f9_807;
long long gea_global_decl_f9_81;
long long gea_global_decl_f9_813;
long long gea_global_decl_f9_819;
long long gea_global_decl_f9_825;
long long gea_global_decl_f9_831;
long long gea_global_decl_f9_837;
long long gea_global_decl_f9_843;
long long gea_global_decl_f9_849;
long long gea_global_decl_f9_855;
long long gea_global_decl_f9_861;
long long gea_global_decl_f9_867;
long long gea_global_decl_f9_87;
long long gea_global_decl_f9_873;
long long gea_global_decl_f9_879;
gea::CallableObject<double(double)> gea_global_decl_f9_882;
long long gea_global_decl_f9_9;
gea::CallableObject<double(double)> gea_global_decl_f9_913;
long long gea_global_decl_f9_93;
long long gea_global_decl_f9_99;
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_63(const gea::Ref<gea_class_decl_f6_55>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_71(const gea::Ref<gea_class_decl_f6_55>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_79(const gea::Ref<gea_class_decl_f6_55>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_87(const gea::Ref<gea_class_decl_f6_55>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f6_95(const gea::Ref<gea_class_decl_f6_55>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f6_103(const gea::Ref<gea_class_decl_f6_55>& gea_this);
void gea_body_fn_decl_f6_235(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f6_254(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f6_276(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f6_295(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f6_317(const gea::Ref<gea_class_decl_f6_55>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7);
void gea_body_fn_decl_f6_409(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f6_436(const gea::Ref<gea_class_decl_f6_55>& gea_this, double gea_arg_0, double gea_arg_1);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f2_793(const gea::Ref<gea_class_decl_f2_654>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f2_804(const gea::Ref<gea_class_decl_f2_654>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f2_815(const gea::Ref<gea_class_decl_f2_654>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_826(const gea::Ref<gea_class_decl_f2_654>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_837(const gea::Ref<gea_class_decl_f2_654>& gea_this);
gea::Ref<gea_class_decl_f6_55> gea_body_fn_decl_f2_889(const gea::Ref<gea_class_decl_f2_654>& gea_this);
gea::Ref<gea_class_decl_f4_175> gea_body_fn_decl_f2_897(const gea::Ref<gea_class_decl_f2_654>& gea_this);
void gea_body_fn_decl_f2_915(const gea::Ref<gea_class_decl_f2_654>& gea_this);
void gea_body_fn_decl_f2_943(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f2_1030(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
void gea_body_fn_decl_f2_1054(const gea::Ref<gea_class_decl_f2_654>& gea_this);
void gea_body_fn_decl_f2_1431(const gea::Ref<gea_class_decl_f2_654>& gea_this);
void gea_body_fn_decl_f2_1459(const gea::Ref<gea_class_decl_f2_654>& gea_this);
void gea_body_fn_decl_f2_1492(const gea::Ref<gea_class_decl_f2_654>& gea_this);
void gea_body_fn_decl_f2_1522(const gea::Ref<gea_class_decl_f2_654>& gea_this);
void gea_body_fn_decl_f2_1552(const gea::Ref<gea_class_decl_f2_654>& gea_this);
void gea_body_fn_decl_f2_1582(const gea::Ref<gea_class_decl_f2_654>& gea_this);
void gea_body_fn_decl_f2_1643(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0);
void gea_body_fn_decl_f2_1748(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7);
long long gea_body_fn_decl_f2_2027(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
long long gea_body_fn_decl_f2_2066(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
long long gea_body_fn_decl_f2_2105(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
double gea_body_fn_decl_f2_2144(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
double gea_body_fn_decl_f2_2183(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
long long gea_body_fn_decl_f2_2223(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0);
long long gea_body_fn_decl_f2_2244(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0);
long long gea_body_fn_decl_f2_2296(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0);
long long gea_body_fn_decl_f2_2317(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0);
double gea_body_fn_decl_f2_2338(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0);
double gea_body_fn_decl_f2_2359(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0);
long long gea_body_fn_decl_f2_2380(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f2_2534(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f2_2689(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0);
void gea_body_fn_decl_f2_2770(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f2_3374(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9);
long long gea_body_fn_decl_f1_37(double gea_arg_0);
void gea_body_fn_decl_f1_129(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, long long gea_arg_6);
double gea_body_fn_decl_f1_437(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9);
double gea_body_fn_decl_f1_628(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_8);
double gea_body_fn_decl_f1_798(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9);
double gea_body_fn_decl_f1_1042(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9);
double gea_body_fn_decl_f1_1179(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f8_360(const gea::Ref<gea_class_decl_f8_357>& gea_this);
long long gea_body_fn_decl_f8_368(const gea::Ref<gea_class_decl_f8_357>& gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f2_654> gea_arg_2);
long long gea_body_fn_decl_f8_368_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, double gea_arg_0, double gea_arg_1, const gea::Ref<gea_class_decl_f2_654>& gea_arg_2);
void gea_body_fn_decl_f8_851(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f8_851_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f8_1023(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f8_1023_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f8_1130(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f8_1130_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f8_1270(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f8_1270_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f8_1412(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f8_1412_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f8_2744(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f8_2744_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f8_3072(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0);
void gea_body_fn_decl_f8_3072_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0);
void gea_body_fn_decl_f8_3161(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0);
void gea_body_fn_decl_f8_3161_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0);
void gea_body_fn_decl_f8_3196(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
void gea_body_fn_decl_f8_3196_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_110(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_118(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_126(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_134(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_142(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_150(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_158(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_166(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f5_174(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f5_182(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_190(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_198(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f5_206(const gea::Ref<gea_class_decl_f5_97>& gea_this);
void gea_body_fn_decl_f5_418(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2);
void gea_body_fn_decl_f5_449(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4);
void gea_body_fn_decl_f5_526(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5);
void gea_body_fn_decl_f5_566(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f5_609(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3);
void gea_body_fn_decl_f5_643(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4);
void gea_body_fn_decl_f5_680(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f5_723(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5);
void gea_body_fn_decl_f5_763(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f5_830(const gea::Ref<gea_class_decl_f5_97>& gea_this, std::string gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f5_830_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_this, const std::string& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f7_31(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f7_31_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f7_84(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11);
void gea_body_fn_decl_f7_84_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11);
void gea_body_fn_decl_f7_182(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, double gea_arg_7, long long gea_arg_8, long long gea_arg_9, long long gea_arg_10, long long gea_arg_11, long long gea_arg_12, bool gea_arg_13);
void gea_body_fn_decl_f7_182_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, const std::string& gea_arg_5, const std::string& gea_arg_6, double gea_arg_7, long long gea_arg_8, long long gea_arg_9, long long gea_arg_10, long long gea_arg_11, long long gea_arg_12, bool gea_arg_13);
std::string gea_body_fn_decl_f0_339(double gea_arg_0);
void gea_body_fn_decl_f0_393(const gea::Ref<gea_class_decl_f0_390>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, gea::Ref<gea_class_decl_f5_97> gea_arg_1);
void gea_body_fn_decl_f0_393_stable_borrow(const gea::Ref<gea_class_decl_f0_390>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, const gea::Ref<gea_class_decl_f5_97>& gea_arg_1);
gea::Ref<gea_class_decl_f8_357> gea_body_fn_decl_f10_56(const gea::Ref<gea_class_decl_f10_31>& gea_this);
gea::Ref<gea_class_decl_f0_390> gea_body_fn_decl_f10_63(const gea::Ref<gea_class_decl_f10_31>& gea_this);
void gea_body_fn_decl_f10_70(const gea::Ref<gea_class_decl_f10_31>& gea_this);
long long gea_body_fn_decl_f10_178(const gea::Ref<gea_class_decl_f10_31>& gea_this);
double gea_body_fn_decl_f10_279(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f10_330(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f10_381(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_417(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_453(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
long long gea_body_fn_decl_f10_501(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f10_543(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f10_585(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8);
long long gea_body_fn_decl_f10_666(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_757(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10);
double gea_body_fn_decl_f10_843(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_895(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_924(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_955(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_986(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_1017(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_1049(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_1081(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_1112(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_1171(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_1230(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_1289(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_1348(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_1407(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_1466(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_1499(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_1528(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_1584(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_1640(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_1696(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_1752(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_1808(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_1864(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_1920(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_1976(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_2032(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_2088(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_2144(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_2173(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_2229(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_2266(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_2295(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_2324(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_2353(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_2382(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f10_2411(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_2440(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_2477(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_2514(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_2551(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f10_2588(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_2625(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_2662(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1);
[[maybe_unused]] void gea_body_region_node_f10_SourceFile_0_module_body();
double gea_body_fn_decl_f10_2714();
double gea_body_fn_decl_f10_2723(double gea_arg_0);
double gea_body_fn_decl_f10_2736(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f10_2761(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f10_2786(double gea_arg_0);
double gea_body_fn_decl_f10_2799(double gea_arg_0);
double gea_body_fn_decl_f10_2812(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f10_2837(double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f10_2858(double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f10_2879(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8);
double gea_body_fn_decl_f10_2924(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_2941(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10);
double gea_body_fn_decl_f10_2994(double gea_arg_0);
double gea_body_fn_decl_f10_3007(double gea_arg_0);
double gea_body_fn_decl_f10_3020(double gea_arg_0);
double gea_body_fn_decl_f10_3033(double gea_arg_0);
double gea_body_fn_decl_f10_3046(double gea_arg_0);
double gea_body_fn_decl_f10_3059(double gea_arg_0);
double gea_body_fn_decl_f10_3072(double gea_arg_0);
double gea_body_fn_decl_f10_3085(double gea_arg_0);
double gea_body_fn_decl_f10_3098(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3115(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3132(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3149(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3166(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3183(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3200(double gea_arg_0);
double gea_body_fn_decl_f10_3213(double gea_arg_0);
double gea_body_fn_decl_f10_3226(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3243(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3260(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3277(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3294(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3311(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3328(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3345(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3362(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3379(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3396(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3413(double gea_arg_0);
double gea_body_fn_decl_f10_3426(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3443(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3460(double gea_arg_0);
double gea_body_fn_decl_f10_3473(double gea_arg_0);
double gea_body_fn_decl_f10_3486(double gea_arg_0);
double gea_body_fn_decl_f10_3499(double gea_arg_0);
double gea_body_fn_decl_f10_3512(double gea_arg_0);
double gea_body_fn_decl_f10_3525(double gea_arg_0);
double gea_body_fn_decl_f10_3538(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3555(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3572(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3589(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3606(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3623(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f10_3640(double gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_208(const gea::Ref<gea_class_decl_f4_175>& gea_this, long long gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f4_261(const gea::Ref<gea_class_decl_f4_175>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3);
void gea_body_fn_decl_f4_427(const gea::Ref<gea_class_decl_f4_175>& gea_this);
double gea_body_fn_decl_f4_474(const gea::Ref<gea_class_decl_f4_175>& gea_this);
long long gea_body_fn_decl_f4_498(const gea::Ref<gea_class_decl_f4_175>& gea_this);
void gea_body_fn_decl_f6_111(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5);
void gea_body_fn_decl_f6_223(const gea::Ref<gea_class_decl_f6_55>& gea_this);
double gea_body_fn_decl_f2_922(const gea::Ref<gea_class_decl_f2_654>& gea_this);
double gea_body_fn_decl_f2_1634(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_1712(const gea::Ref<gea_class_decl_f2_654>& gea_this);
double gea_body_fn_decl_f2_1729(const gea::Ref<gea_class_decl_f2_654>& gea_this);
double gea_body_fn_decl_f2_2488(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f1_72(const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f5_219(const gea::Ref<gea_class_decl_f5_97>& gea_this);
void gea_body_fn_decl_f5_238(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, long long gea_arg_7, double gea_arg_8, long long gea_arg_9, double gea_arg_10, long long gea_arg_11);
[[maybe_unused]] void gea_body_region_node_f7_SourceFile_0_module_body();
gea::Ref<gea_class_decl_f2_654> gea_body_fn_decl_f10_100(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
gea::Ref<gea_class_decl_f5_97> gea_body_fn_decl_f10_139(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f10_230(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f4_16(double gea_arg_0);
double gea_body_fn_decl_f4_40(double gea_arg_0, double gea_arg_1, long long gea_arg_2);
bool gea_body_fn_decl_f4_70(double gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5);
bool gea_body_fn_decl_f4_122(double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4);
[[maybe_unused]] void gea_body_region_node_f6_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f9_SourceFile_0_module_body();
long long gea_body_fn_decl_f9_882(long long gea_arg_0);
double gea_body_fn_decl_f9_913(long long gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f2_SourceFile_0_module_body();
std::string gea_body_fn_decl_f2_259(double gea_arg_0);
std::string gea_body_fn_decl_f2_367(double gea_arg_0);
std::string gea_body_fn_decl_f2_419(double gea_arg_0);
std::string gea_body_fn_decl_f2_457(double gea_arg_0);
std::string gea_body_fn_decl_f2_495(double gea_arg_0);
long long gea_body_fn_decl_f2_981(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f2_2443(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f1_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f8_SourceFile_0_module_body();
long long gea_body_fn_decl_f8_320(double gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f5_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f12_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f4_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f0_SourceFile_0_module_body();
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f2_654>>> gea_body_fn_decl_f10_34(const gea::Ref<gea_class_decl_f10_31>& gea_this);
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f5_97>>> gea_body_fn_decl_f10_45(const gea::Ref<gea_class_decl_f10_31>& gea_this);
long long gea_body_fn_decl_f2_767(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_848(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f4_178(const gea::Ref<gea_class_decl_f4_175>& gea_this);
long long gea_body_fn_decl_f4_183(const gea::Ref<gea_class_decl_f4_175>& gea_this);
long long gea_body_fn_decl_f4_188(const gea::Ref<gea_class_decl_f4_175>& gea_this);
long long gea_body_fn_decl_f4_193(const gea::Ref<gea_class_decl_f4_175>& gea_this);
long long gea_body_fn_decl_f4_198(const gea::Ref<gea_class_decl_f4_175>& gea_this);
long long gea_body_fn_decl_f4_203(const gea::Ref<gea_class_decl_f4_175>& gea_this);
long long gea_body_fn_decl_f6_58(const gea::Ref<gea_class_decl_f6_55>& gea_this);
long long gea_body_fn_decl_f2_657(const gea::Ref<gea_class_decl_f2_654>& gea_this);
double gea_body_fn_decl_f2_662(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_667(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_672(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_677(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_682(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_687(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_692(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_697(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_702(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_707(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_712(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_717(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_722(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_727(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_732(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_737(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_742(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_747(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_752(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_757(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_762(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_773(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_778(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_783(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_788(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_854(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_859(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_864(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_869(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_874(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_879(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_884(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_905(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f2_910(const gea::Ref<gea_class_decl_f2_654>& gea_this);
long long gea_body_fn_decl_f5_100(const gea::Ref<gea_class_decl_f5_97>& gea_this);
long long gea_body_fn_decl_f5_105(const gea::Ref<gea_class_decl_f5_97>& gea_this);
long long gea_body_fn_decl_f5_214(const gea::Ref<gea_class_decl_f5_97>& gea_this);
bool gea_class_decl_f10_31::gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
}
bool gea_class_decl_f10_31::gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
}
void gea_class_decl_f10_31::gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
}
void gea_class_decl_f10_31::gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
}
bool gea_class_decl_f10_31::gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
}
bool gea_class_decl_f10_31::gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
}
void gea_class_decl_f10_31::gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    if (gea_present_states) gea_declared.push_back(gea::PropertyKey::string("states"));
    if (gea_present_buffers) gea_declared.push_back(gea::PropertyKey::string("buffers"));
    if (gea_present_controller) gea_declared.push_back(gea::PropertyKey::string("controller"));
    if (gea_present_renderer) gea_declared.push_back(gea::PropertyKey::string("renderer"));
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
}
bool gea_class_decl_f10_31::gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    if (gea_present_states && gea_attributes_states.enumerable) gea_out.push_back("states");
    if (gea_present_buffers && gea_attributes_buffers.enumerable) gea_out.push_back("buffers");
    if (gea_present_controller && gea_attributes_controller.enumerable) gea_out.push_back("controller");
    if (gea_present_renderer && gea_attributes_renderer.enumerable) gea_out.push_back("renderer");
    return true;
}
bool gea_class_decl_f2_654::gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
}
bool gea_class_decl_f2_654::gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
}
void gea_class_decl_f2_654::gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
}
void gea_class_decl_f2_654::gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
}
bool gea_class_decl_f2_654::gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
}
bool gea_class_decl_f2_654::gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
}
void gea_class_decl_f2_654::gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    gea::detail::appendNativeStringFieldKeys(*this, gea_stringFieldMetadata, gea_declared);
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
}
bool gea_class_decl_f2_654::gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    gea::detail::appendNativeEnumerableStringFieldKeys(*this, gea_stringFieldMetadata, gea_out);
    return true;
}
inline constexpr char gea_decl_tag_fn_decl_f6_63 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_71 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_79 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_87 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_95 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_103 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_235 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_254 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_276 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_295 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_317 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_409 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_436 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_793 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_804 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_815 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_826 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_837 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_889 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_897 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_915 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_943 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1030 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1054 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1431 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1459 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1492 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1522 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1552 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1582 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1643 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1748 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2027 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2066 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2105 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2144 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2183 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2223 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2244 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2296 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2317 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2338 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2359 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2380 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2534 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2689 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2770 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_3374 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_37 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_129 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_437 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_628 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_798 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1042 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1179 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_360 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_368 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_851 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_1023 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_1130 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_1270 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_1412 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_2744 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_3072 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_3161 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_3196 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_110 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_118 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_126 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_134 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_142 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_150 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_158 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_166 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_174 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_182 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_190 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_198 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_206 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_418 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_449 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_526 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_566 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_609 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_643 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_680 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_723 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_763 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_830 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_31 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_84 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_182 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_339 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_393 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_56 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_63 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_70 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_178 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_279 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_330 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_381 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_417 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_453 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_501 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_543 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_585 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_666 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_757 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_843 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_895 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_924 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_955 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_986 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1017 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1049 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1081 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1112 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1171 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1230 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1289 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1348 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1407 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1466 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1499 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1528 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1584 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1640 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1696 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1752 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1808 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1864 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1920 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_1976 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2032 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2088 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2144 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2173 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2229 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2266 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2295 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2324 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2353 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2382 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2411 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2440 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2477 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2514 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2551 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2588 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2625 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2662 = 0;
inline constexpr char gea_decl_tag_region_node_f10_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2714 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2723 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2736 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2761 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2786 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2799 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2812 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2837 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2858 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2879 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2924 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2941 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_2994 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3007 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3020 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3033 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3046 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3059 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3072 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3085 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3098 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3115 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3132 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3149 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3166 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3183 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3200 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3213 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3226 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3243 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3260 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3277 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3294 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3311 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3328 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3345 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3362 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3379 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3396 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3413 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3426 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3443 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3460 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3473 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3486 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3499 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3512 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3525 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3538 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3555 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3572 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3589 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3606 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3623 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_3640 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_208 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_261 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_427 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_474 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_498 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_111 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_223 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_922 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1634 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1712 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1729 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2488 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_72 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_219 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_238 = 0;
inline constexpr char gea_decl_tag_region_node_f7_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_100 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_139 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_230 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_16 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_40 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_70 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_122 = 0;
inline constexpr char gea_decl_tag_region_node_f6_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f9_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_882 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_913 = 0;
inline constexpr char gea_decl_tag_region_node_f2_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_259 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_367 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_419 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_457 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_495 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_981 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_2443 = 0;
inline constexpr char gea_decl_tag_region_node_f1_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f8_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_320 = 0;
inline constexpr char gea_decl_tag_region_node_f5_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f12_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f4_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f0_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_34 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_45 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_767 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_848 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_178 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_183 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_188 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_193 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_198 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_203 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_58 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_657 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_662 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_667 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_672 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_677 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_682 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_687 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_692 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_697 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_702 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_707 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_712 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_717 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_722 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_727 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_732 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_737 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_742 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_747 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_752 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_757 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_762 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_773 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_778 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_783 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_788 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_854 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_859 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_864 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_869 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_874 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_879 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_884 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_905 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_910 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_100 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_105 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_214 = 0;
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_63_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this) { return gea_body_fn_decl_f6_63(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_71_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this) { return gea_body_fn_decl_f6_71(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_79_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this) { return gea_body_fn_decl_f6_79(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_87_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this) { return gea_body_fn_decl_f6_87(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f6_95_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this) { return gea_body_fn_decl_f6_95(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f6_103_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this) { return gea_body_fn_decl_f6_103(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f6_235_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this, double gea_arg_0) { gea_body_fn_decl_f6_235(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_254_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f6_254(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_276_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this, double gea_arg_0) { gea_body_fn_decl_f6_276(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_295_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f6_295(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_317_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f6_317(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_409_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this, double gea_arg_0) { gea_body_fn_decl_f6_409(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_436_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f6_436(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f2_793_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_793(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f2_804_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_804(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f2_815_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_815(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_826_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_826(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_837_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_837(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f6_55> gea_body_fn_decl_f2_889_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_889(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f4_175> gea_body_fn_decl_f2_897_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_897(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_915_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { gea_body_fn_decl_f2_915(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_943_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { gea_body_fn_decl_f2_943(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_1030_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f2_1030(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2))); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1054_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { gea_body_fn_decl_f2_1054(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1431_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { gea_body_fn_decl_f2_1431(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1459_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { gea_body_fn_decl_f2_1459(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1492_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { gea_body_fn_decl_f2_1492(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1522_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { gea_body_fn_decl_f2_1522(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1552_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { gea_body_fn_decl_f2_1552(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1582_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { gea_body_fn_decl_f2_1582(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1643_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { gea_body_fn_decl_f2_1643(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1748_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f2_1748(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2027_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f2_2027(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2066_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f2_2066(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2105_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f2_2105(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2144_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f2_2144(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2183_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f2_2183(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2223_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f2_2223(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2244_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f2_2244(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2296_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f2_2296(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2317_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f2_2317(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2338_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return gea_body_fn_decl_f2_2338(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2359_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return gea_body_fn_decl_f2_2359(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2380_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f2_2380(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static void gea_body_fn_decl_f2_2534_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f2_2534(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2689_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return gea_body_fn_decl_f2_2689(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f2_2770_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f2_2770(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f2_3374_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9) { gea_body_fn_decl_f2_3374(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_37_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f1_37(std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static void gea_body_fn_decl_f1_129_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f1_129(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_437_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Ref<gea::TypedArray<int32_t>> gea_arg_9) { return gea_body_fn_decl_f1_437(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7), static_cast<long long>(gea_arg_8), std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_628_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, gea::Ref<gea::TypedArray<int32_t>> gea_arg_8) { return gea_body_fn_decl_f1_628(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7), std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_8)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_798_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Ref<gea::TypedArray<int32_t>> gea_arg_9) { return gea_body_fn_decl_f1_798(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7), static_cast<long long>(gea_arg_8), std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_1042_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Ref<gea::TypedArray<int32_t>> gea_arg_9) { return gea_body_fn_decl_f1_1042(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7), static_cast<long long>(gea_arg_8), std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_1179_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Ref<gea::TypedArray<int32_t>> gea_arg_9) { return gea_body_fn_decl_f1_1179(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7), static_cast<long long>(gea_arg_8), std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_9)); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f8_360_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this) { return gea_body_fn_decl_f8_360(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f8_368_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f2_654> gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f8_368_stable_borrow(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f8_851_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f8_851_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f8_1023_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f8_1023_stable_borrow(gea_this, gea_arg_0, static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f8_1130_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f8_1130_stable_borrow(gea_this, gea_arg_0, static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f8_1270_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f8_1270_stable_borrow(gea_this, gea_arg_0, static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f8_1412_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) { gea_body_fn_decl_f8_1412_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<gea::Optional<double>>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f8_2744_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) { gea_body_fn_decl_f8_2744_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<gea::Optional<double>>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f8_3072_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0) { gea_body_fn_decl_f8_3072_stable_borrow(gea_this, gea_arg_0); }
[[maybe_unused]] static void gea_body_fn_decl_f8_3161_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0) { gea_body_fn_decl_f8_3161_stable_borrow(gea_this, gea_arg_0); }
[[maybe_unused]] static void gea_body_fn_decl_f8_3196_thunk(void*, gea::Ref<gea_class_decl_f8_357> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f8_3196_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_110_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_110(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_118_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_118(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_126_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_126(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_134_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_134(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_142_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_142(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_150_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_150(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_158_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_158(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_166_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_166(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f5_174_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_174(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f5_182_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_182(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_190_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_190(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_198_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_198(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f5_206_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_206(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f5_418_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f5_418(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_449_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f5_449(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_526_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f5_526(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_566_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f5_566(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_609_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f5_609(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_643_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f5_643(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_680_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f5_680(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_723_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f5_723(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_763_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f5_763(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_830_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, std::string gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6) { gea_body_fn_decl_f5_830_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<gea::Optional<double>>(gea_arg_5), std::forward<gea::Optional<double>>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_31_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f7_31_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_84_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, std::string gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11) { gea_body_fn_decl_f7_84_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), gea_arg_5, static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7), static_cast<long long>(gea_arg_8), std::forward<gea::Optional<double>>(gea_arg_9), std::forward<gea::Optional<double>>(gea_arg_10), std::forward<gea::Optional<double>>(gea_arg_11)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_182_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, bool gea_arg_13) { gea_body_fn_decl_f7_182_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), gea_arg_5, gea_arg_6, std::forward<double>(gea_arg_7), static_cast<long long>(gea_arg_8), static_cast<long long>(gea_arg_9), static_cast<long long>(gea_arg_10), static_cast<long long>(gea_arg_11), static_cast<long long>(gea_arg_12), std::forward<bool>(gea_arg_13)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f0_339_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f0_339(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f0_393_thunk(void*, gea::Ref<gea_class_decl_f0_390> gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, gea::Ref<gea_class_decl_f5_97> gea_arg_1) { gea_body_fn_decl_f0_393_stable_borrow(gea_this, gea_arg_0, gea_arg_1); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f8_357> gea_body_fn_decl_f10_56_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this) { return gea_body_fn_decl_f10_56(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f0_390> gea_body_fn_decl_f10_63_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this) { return gea_body_fn_decl_f10_63(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f10_70_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this) { gea_body_fn_decl_f10_70(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f10_178_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this) { return static_cast<double>(gea_body_fn_decl_f10_178(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_279_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f10_279(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_330_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f10_330(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_381_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_381(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_417_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_417(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_453_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f10_453(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_501_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f10_501(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_543_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f10_543(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_585_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) { return static_cast<double>(gea_body_fn_decl_f10_585(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_666_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_666(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_757_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) { return static_cast<double>(gea_body_fn_decl_f10_757(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9), std::forward<double>(gea_arg_10))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_843_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_843(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_895_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_895(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_924_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f10_924(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_955_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f10_955(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_986_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f10_986(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1017_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_1017(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1049_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f10_1049(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1081_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f10_1081(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1112_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_1112(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1171_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_1171(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1230_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_1230(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1289_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_1289(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1348_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_1348(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1407_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_1407(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1466_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f10_1466(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1499_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_1499(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1528_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_1528(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1584_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_1584(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1640_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_1640(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1696_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_1696(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1752_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_1752(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1808_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_1808(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1864_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_1864(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1920_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_1920(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_1976_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_1976(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2032_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_2032(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2088_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_2088(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2144_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_2144(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2173_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_2173(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2229_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_2229(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2266_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_2266(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2295_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_2295(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2324_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_2324(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2353_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_2353(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2382_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_2382(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2411_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_2411(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2440_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_2440(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2477_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_2477(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2514_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_2514(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2551_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_2551(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2588_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f10_2588(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2625_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_2625(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2662_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_2662(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2714_thunk(void*) { return gea_body_fn_decl_f10_2714(); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2723_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_2723(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2736_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f10_2736(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2761_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f10_2761(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2786_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_2786(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2799_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_2799(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2812_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f10_2812(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2837_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f10_2837(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2858_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f10_2858(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2879_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) { return gea_body_fn_decl_f10_2879(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2924_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_2924(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2941_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) { return gea_body_fn_decl_f10_2941(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9), std::forward<double>(gea_arg_10)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_2994_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_2994(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3007_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3007(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3020_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3020(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3033_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3033(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3046_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3046(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3059_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3059(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3072_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3072(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3085_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3085(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3098_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3098(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3115_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3115(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3132_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3132(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3149_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3149(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3166_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3166(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3183_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3183(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3200_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3200(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3213_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3213(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3226_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3226(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3243_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3243(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3260_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3260(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3277_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3277(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3294_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3294(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3311_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3311(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3328_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3328(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3345_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3345(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3362_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3362(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3379_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3379(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3396_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3396(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3413_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3413(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3426_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3426(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3443_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3443(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3460_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3460(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3473_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3473(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3486_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3486(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3499_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3499(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3512_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3512(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3525_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f10_3525(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3538_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3538(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3555_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3555(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3572_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3572(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3589_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3589(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3606_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3606(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3623_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3623(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_3640_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_3640(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_208_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f4_208(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_261_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f4_261(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_427_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this) { gea_body_fn_decl_f4_427(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f4_474_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this) { return gea_body_fn_decl_f4_474(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f4_498_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_498(gea_this)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_111_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f6_111(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_223_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this) { gea_body_fn_decl_f6_223(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f2_922_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_922(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f2_1634_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_1634(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f2_1712_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_1712(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_1729_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_1729(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2488_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return gea_body_fn_decl_f2_2488(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_72_thunk(void*, gea::Ref<gea::TypedArray<int32_t>> gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f1_72(std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_219_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { gea_body_fn_decl_f5_219(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f5_238_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11) { gea_body_fn_decl_f5_238(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7), std::forward<double>(gea_arg_8), static_cast<long long>(gea_arg_9), std::forward<double>(gea_arg_10), static_cast<long long>(gea_arg_11)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f2_654> gea_body_fn_decl_f10_100_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_100(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f5_97> gea_body_fn_decl_f10_139_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f10_139(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_230_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f10_230(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f4_16_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f4_16(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_40_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f4_40(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static bool gea_body_fn_decl_f4_70_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { return gea_body_fn_decl_f4_70(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static bool gea_body_fn_decl_f4_122_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { return gea_body_fn_decl_f4_122(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_882_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f9_882(static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_913_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_913(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f2_259_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f2_259(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f2_367_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f2_367(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f2_419_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f2_419(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f2_457_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f2_457(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f2_495_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f2_495(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_981_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f2_981(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_2443_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this, double gea_arg_0) { return gea_body_fn_decl_f2_2443(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f8_320_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f8_320(std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f2_654>>> gea_body_fn_decl_f10_34_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this) { return gea_body_fn_decl_f10_34(gea_this); }
[[maybe_unused]] static gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f5_97>>> gea_body_fn_decl_f10_45_thunk(void*, gea::Ref<gea_class_decl_f10_31> gea_this) { return gea_body_fn_decl_f10_45(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f2_767_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_767(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_848_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_848(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_178_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_178(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_183_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_183(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_188_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_188(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_193_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_193(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_198_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_198(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_203_thunk(void*, gea::Ref<gea_class_decl_f4_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_203(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f6_58_thunk(void*, gea::Ref<gea_class_decl_f6_55> gea_this) { return static_cast<double>(gea_body_fn_decl_f6_58(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_657_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_657(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_662_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return gea_body_fn_decl_f2_662(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f2_667_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_667(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_672_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_672(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_677_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_677(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_682_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_682(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_687_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_687(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_692_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_692(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_697_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_697(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_702_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_702(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_707_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_707(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_712_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_712(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_717_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_717(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_722_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_722(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_727_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_727(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_732_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_732(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_737_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_737(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_742_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_742(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_747_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_747(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_752_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_752(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_757_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_757(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_762_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_762(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_773_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_773(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_778_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_778(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_783_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_783(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_788_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_788(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_854_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_854(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_859_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_859(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_864_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_864(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_869_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_869(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_874_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_874(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_879_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_879(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_884_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_884(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_905_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_905(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_910_thunk(void*, gea::Ref<gea_class_decl_f2_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_910(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f5_100_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f5_100(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f5_105_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f5_105(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f5_214_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f5_214(gea_this)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f0_390> gea_construct_decl_f0_390(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f0_390::gea_method_state.get() != gea_method_state) gea_class_decl_f0_390::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f0_390> gea_this = gea::makeRef<gea_class_decl_f0_390>();
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f0_390> gea_construct_decl_f0_390_thunk(void* gea_environment) { return gea_construct_decl_f0_390(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f10_31> gea_construct_decl_f10_31(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f10_31::gea_method_state.get() != gea_method_state) gea_class_decl_f10_31::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f10_31> gea_this = gea::makeRef<gea_class_decl_f10_31>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f10_34(gea_this); gea_this->states = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f10_45(gea_this); gea_this->buffers = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f10_56(gea_this); gea_this->controller = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f10_63(gea_this); gea_this->renderer = gea_field_initializer_value; }
gea_body_fn_decl_f10_70(gea_this);
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f10_31> gea_construct_decl_f10_31_thunk(void* gea_environment) { return gea_construct_decl_f10_31(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f2_654> gea_construct_decl_f2_654(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f2_654::gea_method_state.get() != gea_method_state) gea_class_decl_f2_654::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f2_654> gea_this = gea::makeRef<gea_class_decl_f2_654>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_657(gea_this); gea_this->depth = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_662(gea_this); gea_this->gate = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_667(gea_this); gea_this->mix = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_677(gea_this); gea_this->internalBpm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_682(gea_this); gea_this->effectiveBpm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_687(gea_this); gea_this->syncEnabled = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_692(gea_this); gea_this->divisionIndex = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_697(gea_this); gea_this->activeLength = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_702(gea_this); gea_this->shapeId = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_722(gea_this); gea_this->quantize = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_732(gea_this); gea_this->presetIndex = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_767(gea_this); gea_this->pendingBank = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_793(gea_this); gea_this->stepEnabled = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_804(gea_this); gea_this->stepTie = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_815(gea_this); gea_this->stepRatchet = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_826(gea_this); gea_this->stepLevel = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_837(gea_this); gea_this->stepGateOverride = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_848(gea_this); gea_this->activeDragKnob = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_879(gea_this); gea_this->hoverTarget = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_884(gea_this); gea_this->pressedTarget = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_889(gea_this); gea_this->events = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_897(gea_this); gea_this->dirtyRegion = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_905(gea_this); gea_this->dirty = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_910(gea_this); gea_this->revision = gea_field_initializer_value; }
gea_body_fn_decl_f2_915(gea_this);
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f2_654> gea_construct_decl_f2_654_thunk(void* gea_environment) { return gea_construct_decl_f2_654(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f4_175> gea_construct_decl_f4_175(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f4_175::gea_method_state.get() != gea_method_state) gea_class_decl_f4_175::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f4_175> gea_this = gea::makeRef<gea_class_decl_f4_175>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_178(gea_this); gea_this->hasDirty = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_183(gea_this); gea_this->isFull = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_198(gea_this); gea_this->x1 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_203(gea_this); gea_this->y1 = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f4_175> gea_construct_decl_f4_175_thunk(void* gea_environment) { return gea_construct_decl_f4_175(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f5_97> gea_construct_decl_f5_97(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f5_97::gea_method_state.get() != gea_method_state) gea_class_decl_f5_97::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f5_97> gea_this = gea::makeRef<gea_class_decl_f5_97>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_100(gea_this); gea_this->capacity = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_110(gea_this); gea_this->opcodes = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_118(gea_this); gea_this->x = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_126(gea_this); gea_this->y = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_134(gea_this); gea_this->w = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_142(gea_this); gea_this->h = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_150(gea_this); gea_this->p0 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_158(gea_this); gea_this->p1 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_166(gea_this); gea_this->p2 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_174(gea_this); gea_this->color = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_182(gea_this); gea_this->color2 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_190(gea_this); gea_this->textOffset = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_198(gea_this); gea_this->textLength = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_206(gea_this); gea_this->textArena = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f5_97> gea_construct_decl_f5_97_thunk(void* gea_environment) { return gea_construct_decl_f5_97(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f6_55> gea_construct_decl_f6_55(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f6_55::gea_method_state.get() != gea_method_state) gea_class_decl_f6_55::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f6_55> gea_this = gea::makeRef<gea_class_decl_f6_55>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f6_63(gea_this); gea_this->types = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f6_71(gea_this); gea_this->idA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f6_79(gea_this); gea_this->idB = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f6_87(gea_this); gea_this->idC = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f6_95(gea_this); gea_this->valA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f6_103(gea_this); gea_this->valB = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f6_55> gea_construct_decl_f6_55_thunk(void* gea_environment) { return gea_construct_decl_f6_55(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f8_357> gea_construct_decl_f8_357(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f8_357::gea_method_state.get() != gea_method_state) gea_class_decl_f8_357::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f8_357> gea_this = gea::makeRef<gea_class_decl_f8_357>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f8_360(gea_this); gea_this->modScratch = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f8_357> gea_construct_decl_f8_357_thunk(void* gea_environment) { return gea_construct_decl_f8_357(static_cast<gea::NativeClassMethodState*>(gea_environment)); }

gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_63(const gea::Ref<gea_class_decl_f6_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_71(const gea::Ref<gea_class_decl_f6_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_79(const gea::Ref<gea_class_decl_f6_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f6_87(const gea::Ref<gea_class_decl_f6_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f6_95(const gea::Ref<gea_class_decl_f6_55>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f6_103(const gea::Ref<gea_class_decl_f6_55>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
void gea_body_fn_decl_f6_235(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_111(gea_this, (1), (b0), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f6_254(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0, double gea_arg_1) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_111(gea_this, (2), (b0), (0), (0), (gea_arg_1), (0));
return;
}
void gea_body_fn_decl_f6_276(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_111(gea_this, (3), (b0), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f6_295(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0, double gea_arg_1) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_111(gea_this, (4), (b0), (0), (0), (gea_arg_1), (0));
return;
}
void gea_body_fn_decl_f6_317(const gea::Ref<gea_class_decl_f6_55>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7) {
long long v0;
long long b0;
long long b1;
long long b2;
long long b3;
long long v3;
b0 = gea_arg_2;
b1 = gea_arg_3;
b2 = gea_arg_4;
b3 = gea_arg_5;
v3 = gea::integerBitwiseAnd((b0), (63));
if (!(((b1)) != 0LL)) goto block2;
v0 = (1);
goto block3;
block2:
v0 = (0);
block3:
{
long long v1;
long long v7;
v7 = gea::integerBitwiseOr(v3, (gea::integerLeftShift(v0, (6))));
if (!(((b2)) != 0LL)) goto block5;
v1 = (1);
goto block6;
block5:
v1 = (0);
block6:
{
long long b4;
b4 = (gea::integerBitwiseOr((gea::integerBitwiseOr(v7, (gea::integerLeftShift(v1, (7))))), (gea::integerLeftShift((gea::integerBitwiseAnd((b3), (7))), (8)))));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_111(gea_this, (5), (gea_arg_0), (gea_arg_1), (b4), (gea_arg_6), (gea_arg_7));
return;
}
}
}
void gea_body_fn_decl_f6_409(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0) {
long long v0;
long long b0;
long long v1;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = b0;
if (!(((b0)) != 0LL)) goto block2;
v0 = (1);
goto block3;
block2:
v0 = (0);
block3:
gea_body_fn_decl_f6_111(gea_this, (6), v1, (0), (0), v0, (0));
return;
}
void gea_body_fn_decl_f6_436(const gea::Ref<gea_class_decl_f6_55>& gea_this, double gea_arg_0, double gea_arg_1) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_111(gea_this, (7), (gea_arg_0), (0), (0), (gea_arg_1), (0));
return;
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f2_793(const gea::Ref<gea_class_decl_f2_654>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f2_804(const gea::Ref<gea_class_decl_f2_654>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f2_815(const gea::Ref<gea_class_decl_f2_654>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_826(const gea::Ref<gea_class_decl_f2_654>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_837(const gea::Ref<gea_class_decl_f2_654>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea_class_decl_f6_55> gea_body_fn_decl_f2_889(const gea::Ref<gea_class_decl_f2_654>& ) {

return (gea_global_decl_f6_55.construct());
}
gea::Ref<gea_class_decl_f4_175> gea_body_fn_decl_f2_897(const gea::Ref<gea_class_decl_f2_654>& ) {

return (gea_global_decl_f4_175.construct());
}
void gea_body_fn_decl_f2_915(const gea::Ref<gea_class_decl_f2_654>& gea_this) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1054(gea_this);
return;
}
void gea_body_fn_decl_f2_943(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0) {
double b0;
b0 = (gea_body_fn_decl_f4_40((gea_arg_0), (30), (300)));
gea_this->internalBpm = (b0);
if (!((gea_this->hostSyncActive) == (0))) goto block3;
gea_this->effectiveBpm = (b0);
block3:
return;
}
long long gea_body_fn_decl_f2_1030(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
long long b0;
long long v2;
b0 = gea_arg_2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v2 = gea_body_fn_decl_f2_981(gea_this, (gea_arg_0), (gea_arg_1));
return (v2 + (b0));
}
void gea_body_fn_decl_f2_1054(const gea::Ref<gea_class_decl_f2_654>& gea_this) {
double v0;
double v1;
double v2;
double v6;
double v7;
double v8;
gea::Ref<gea::ArrayObject<double>> v12;
gea::Ref<gea::ArrayObject<double>> b13;
gea::Ref<gea::ArrayObject<double>> v13;
gea::Ref<gea::ArrayObject<double>> b14;
gea::Ref<gea::ArrayObject<double>> v14;
gea::Ref<gea::ArrayObject<double>> b15;
gea::Ref<gea::ArrayObject<double>> v15;
gea::Ref<gea::ArrayObject<double>> b16;
gea::Ref<gea::ArrayObject<double>> v16;
gea::Ref<gea::ArrayObject<double>> b17;
gea::Ref<gea::ArrayObject<double>> v17;
gea::Ref<gea::ArrayObject<double>> b18;
long long b0;
gea::ArrayObject<double>::Cell* gea_dense_0;
gea::ArrayObject<double>::Cell* gea_dense_1;
gea::ArrayObject<double>::Cell* gea_dense_2;
gea::ArrayObject<double>::Cell* gea_dense_3;
gea::ArrayObject<double>::Cell* gea_dense_4;
gea::ArrayObject<double>::Cell* gea_dense_5;
bool gea_dense_ok_0;
v12 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v12[] = {
  (2), (1), (0), (1), (1), (1), (2), (1), (1), (0), (2), (1), (1), (0), (1), (0),
};
gea::runtime::array::appendTable(v12, gea_table_v12, 16);
b13 = std::move(v12);
v13 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v13[] = {
  (1), (0), (0), (0), (0), (0), (1), (1), (0), (0), (0), (0), (0), (0), (0), (0),
};
gea::runtime::array::appendTable(v13, gea_table_v13, 16);
b14 = std::move(v13);
v14 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v14[] = {
  (0), (0), (0), (1), (0), (1), (0), (0), (0), (0), (0), (1), (0), (0), (0), (0),
};
gea::runtime::array::appendTable(v14, gea_table_v14, 16);
b15 = std::move(v14);
v15 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v15[] = {
  (2), (0), (1), (1), (2), (0), (1), (0), (2), (1), (0), (1), (1), (1), (0), (2),
};
gea::runtime::array::appendTable(v15, gea_table_v15, 16);
b16 = std::move(v15);
v16 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v16[] = {
  (0), (0), (1), (0), (0), (0), (0), (0), (1), (0), (0), (0), (1), (0), (0), (0),
};
gea::runtime::array::appendTable(v16, gea_table_v16, 16);
b17 = std::move(v16);
v17 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v17[] = {
  (1), (0), (0), (0), (1), (0), (1), (0), (0), (0), (0), (1), (0), (0), (0), (1),
};
gea::runtime::array::appendTable(v17, gea_table_v17, 16);
b18 = std::move(v17);
b0 = (0);
gea_dense_0 = b13->cells.data();
gea_dense_1 = b14->cells.data();
gea_dense_2 = b15->cells.data();
gea_dense_3 = b16->cells.data();
gea_dense_4 = b17->cells.data();
gea_dense_5 = b18->cells.data();
gea_dense_ok_0 = b13->hasOrdinaryDenseStorage() && b13->holes.empty() && gea::denseIndexWindow(b13->cells.size(), b0, 0, (32), 1, false, false) && b14->hasOrdinaryDenseStorage() && b14->holes.empty() && gea::denseIndexWindow(b14->cells.size(), b0, 0, (32), 1, false, false) && b15->hasOrdinaryDenseStorage() && b15->holes.empty() && gea::denseIndexWindow(b15->cells.size(), b0, 0, (32), 1, false, false) && b16->hasOrdinaryDenseStorage() && b16->holes.empty() && gea::denseIndexWindow(b16->cells.size(), b0, 0, (32), 1, false, false) && b17->hasOrdinaryDenseStorage() && b17->holes.empty() && gea::denseIndexWindow(b17->cells.size(), b0, 0, (32), 1, false, false) && b18->hasOrdinaryDenseStorage() && b18->holes.empty() && gea::denseIndexWindow(b18->cells.size(), b0, 0, (32), 1, false, false);
block1:
if (!(((b0)) < 32LL)) goto block5;
if (!(((b0)) < 16LL)) goto block7;
v0 = ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_0[static_cast<std::size_t>((b0))].value : b13->readElementAtIndex((b0))));
goto block8;
block7:
v0 = (0);
block8:
{
double b12;
b12 = v0;
if (!(((b0)) < 16LL)) goto block10;
v1 = ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_1[static_cast<std::size_t>((b0))].value : b14->readElementAtIndex((b0))));
goto block11;
block10:
v1 = (0);
block11:
{
double b11;
b11 = v1;
if (!(((b0)) < 16LL)) goto block13;
v2 = ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_2[static_cast<std::size_t>((b0))].value : b15->readElementAtIndex((b0))));
goto block14;
block13:
v2 = (0);
block14:
{
long long v3;
double b10;
b10 = v2;
if (!((b12) > (0))) goto block16;
v3 = (1);
goto block17;
block16:
v3 = (0);
block17:
{
double v4;
long long b9;
b9 = v3;
if (!((b12) == (2))) goto block19;
v4 = (1);
goto block20;
block19:
v4 = (0.85);
block20:
{
double v5;
double b8;
b8 = v4;
if (!((b10) != (0))) goto block22;
v5 = (0.25);
goto block23;
block22:
v5 = (-(1));
block23:
{
double b7;
b7 = v5;
if (!(((b0)) < 16LL)) goto block25;
v6 = ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_3[static_cast<std::size_t>((b0))].value : b16->readElementAtIndex((b0))));
goto block26;
block25:
v6 = (0);
block26:
{
double b6;
b6 = v6;
if (!(((b0)) < 16LL)) goto block28;
v7 = ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_4[static_cast<std::size_t>((b0))].value : b17->readElementAtIndex((b0))));
goto block29;
block28:
v7 = (0);
block29:
{
double b5;
b5 = v7;
if (!(((b0)) < 16LL)) goto block31;
v8 = ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_5[static_cast<std::size_t>((b0))].value : b18->readElementAtIndex((b0))));
goto block32;
block31:
v8 = (0);
block32:
{
long long v9;
double b4;
b4 = v8;
if (!((b6) > (0))) goto block34;
v9 = (1);
goto block35;
block34:
v9 = (0);
block35:
{
double v10;
long long b3;
b3 = v9;
if (!((b6) == (2))) goto block37;
v10 = (1);
goto block38;
block37:
v10 = (0.85);
block38:
{
double v11;
double b2;
b2 = v10;
if (!((b4) != (0))) goto block40;
v11 = (0.25);
goto block41;
block40:
v11 = (-(1));
block41:
{
double b1;
b1 = v11;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1748(gea_this, (0), (0), (b0), (b9), (b11), (1), (b8), (b7));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1748(gea_this, (0), (1), (b0), (b9), (b11), (1), (b8), (b7));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1748(gea_this, (1), (0), (b0), (b3), (b5), (1), (b2), (b1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1748(gea_this, (1), (1), (b0), (b3), (b5), (1), (b2), (b1));
b0 = ((b0) + 1);
goto block1;
}
}
}
}
}
}
}
}
}
}
}
}
block5:
gea_this->activeLength = (16);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1431(gea_this);
return;
}
void gea_body_fn_decl_f2_1431(const gea::Ref<gea_class_decl_f2_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_208(gea_this->dirtyRegion, (900), (420));
return;
}
void gea_body_fn_decl_f2_1459(const gea::Ref<gea_class_decl_f2_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_261(gea_this->dirtyRegion, (0), (0), (900), (static_cast<long long>((54)) + (2)));
return;
}
void gea_body_fn_decl_f2_1492(const gea::Ref<gea_class_decl_f2_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_261(gea_this->dirtyRegion, (20), (66), (248), (140));
return;
}
void gea_body_fn_decl_f2_1522(const gea::Ref<gea_class_decl_f2_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_261(gea_this->dirtyRegion, (282), (66), (598), (140));
return;
}
void gea_body_fn_decl_f2_1552(const gea::Ref<gea_class_decl_f2_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_261(gea_this->dirtyRegion, (20), (218), (860), (186));
return;
}
void gea_body_fn_decl_f2_1582(const gea::Ref<gea_class_decl_f2_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_261(gea_this->dirtyRegion, (static_cast<long long>((34)) - (10)), (static_cast<long long>((256)) - (10)), (static_cast<double>((832)) + (20)), (static_cast<long long>((98)) + (26)));
return;
}
void gea_body_fn_decl_f2_1643(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0) {
double v2;
double b0;
v2 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_0)));
b0 = (gea_body_fn_decl_f4_40(v2, (1), (32)));
if (!((gea_this->activeLength) == (b0))) goto block3;
return;
block3:
gea_this->activeLength = (b0);
if (!((gea_this->activeLength) <= (16))) goto block9;
{
bool v0;
v0 = ((gea_this->gridPage) != (0));
if (!(v0)) goto block9;
gea_this->gridPage = (0);
}
block9:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_this);
return;
}
void gea_body_fn_decl_f2_1748(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_3;
b3 = gea_arg_5;
if (((b1)) < 0LL) goto block4;
{
bool v0;
v0 = (((b1)) >= 32LL);
if (v0) goto block4;
{
long long v1;
long long b4;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f2_1030(gea_this, (gea_arg_0), (b0), (b1)));
if (!(((b2)) != 0LL)) goto block8;
v1 = (1);
goto block9;
block8:
v1 = (0);
block9:
{
long long v2;
long long b5;
b5 = v1;
if (!(((b3)) < 1LL)) goto block11;
v2 = (1);
goto block12;
block11:
{
long long v3;
if (!(((b3)) > 4LL)) goto block14;
v3 = (4);
goto block15;
block14:
v3 = (gea::integerBitwiseOr((b3), (0)));
block15:
v2 = v3;
}
block12:
{
bool v4;
long long b6;
bool v31;
b6 = v2;
v31 = ((b5)) != 0LL;
if (!(v31)) goto block17;
v4 = (((b6)) == 1LL);
goto block18;
block17:
v4 = v31;
block18:
{
long long v6;
if (!(v4)) goto block23;
{
bool v5;
v5 = ((gea_arg_4) != (0));
if (!(v5)) goto block23;
v6 = (1);
goto block24;
}
block23:
v6 = (0);
block24:
{
double v7;
long long b7;
double b8;
b7 = v6;
b8 = (gea_body_fn_decl_f4_16((gea_arg_6)));
if (!((gea_arg_7) < (0))) goto block26;
v7 = (-(1));
goto block27;
block26:
{
double v42;
v42 = gea_body_fn_decl_f4_40((gea_arg_7), (0.01), (1));
v7 = v42;
}
block27:
{
bool v8;
double b9;
bool v44;
b9 = v7;
v44 = ((b7)) != 0LL;
if (!(v44)) goto block29;
v8 = ((b9) >= (0));
goto block30;
block29:
v8 = v44;
block30:
if (!(v8)) goto block36;
{
bool v9;
v9 = ((b9) <= (0.4));
if (!(v9)) goto block36;
b9 = (-(1));
}
block36:
{
bool v10;
bool v53;
v53 = (gea_this->stepEnabled->elementIntegerAtIndex((b4))) == (b5);
if (!(v53)) goto block38;
v10 = ((gea_this->stepTie->elementIntegerAtIndex((b4))) == (b7));
goto block39;
block38:
v10 = v53;
block39:
{
bool v11;
if (!(v10)) goto block41;
v11 = ((gea_this->stepRatchet->elementIntegerAtIndex((b4))) == (b6));
goto block42;
block41:
v11 = v10;
block42:
{
bool v12;
if (!(v11)) goto block44;
{
double v66;
v66 = std::fabs(static_cast<double>(((gea_this->stepLevel->elementAtIndex((b4))) - (b8))));
v12 = (v66 < (0.000001));
goto block45;
}
block44:
v12 = v11;
block45:
if (!(v12)) goto block51;
{
bool v13;
double v72;
v72 = std::fabs(static_cast<double>(((gea_this->stepGateOverride->elementAtIndex((b4))) - (b9))));
v13 = (v72 < (0.000001));
if (!(v13)) goto block51;
return;
}
block51:
gea_this->stepEnabled->setElementIntegerAtIndex((b4), (b5));
gea_this->stepTie->setElementIntegerAtIndex((b4), (b7));
gea_this->stepRatchet->setElementIntegerAtIndex((b4), (b6));
gea_this->stepLevel->setElementAtIndex((b4), (b8));
gea_this->stepGateOverride->setElementAtIndex((b4), (b9));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_this);
return;
}
}
}
}
}
}
}
}
}
}
block4:
return;
}
long long gea_body_fn_decl_f2_2027(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
long long b0;
b0 = gea_arg_2;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
{
long long v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f2_1030(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepEnabled->elementIntegerAtIndex(v8));
}
}
block4:
return (0);
}
long long gea_body_fn_decl_f2_2066(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
long long b0;
b0 = gea_arg_2;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
{
long long v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f2_1030(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepTie->elementIntegerAtIndex(v8));
}
}
block4:
return (0);
}
long long gea_body_fn_decl_f2_2105(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
long long b0;
b0 = gea_arg_2;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
{
long long v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f2_1030(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepRatchet->elementIntegerAtIndex(v8));
}
}
block4:
return (1);
}
double gea_body_fn_decl_f2_2144(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
long long b0;
b0 = gea_arg_2;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
{
long long v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f2_1030(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepLevel->elementAtIndex(v8));
}
}
block4:
return (1);
}
double gea_body_fn_decl_f2_2183(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
long long b0;
b0 = gea_arg_2;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
{
long long v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f2_1030(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepGateOverride->elementAtIndex(v8));
}
}
block4:
return (-(1));
}
long long gea_body_fn_decl_f2_2223(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0) {
long long b0;
double v0;
double v1;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f2_1729(gea_this);
return (gea_body_fn_decl_f2_2027(gea_this, v0, v1, (b0)));
}
long long gea_body_fn_decl_f2_2244(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0) {
long long b0;
double b1;
double b2;
long long v6;
b0 = gea_arg_0;
b1 = (gea_this->selectedBank);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f2_1729(gea_this));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f2_2027(gea_this, (b1), (b2), (b0));
if (!((v6) == 0LL)) goto block3;
return (0);
block3:
{
long long v0;
double v11;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v11 = gea_body_fn_decl_f2_2144(gea_this, (b1), (b2), (b0));
if (!(v11 >= (0.94))) goto block5;
v0 = (2);
goto block6;
block5:
v0 = (1);
block6:
return v0;
}
}
long long gea_body_fn_decl_f2_2296(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0) {
long long b0;
double v0;
double v1;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f2_1729(gea_this);
return (gea_body_fn_decl_f2_2066(gea_this, v0, v1, (b0)));
}
long long gea_body_fn_decl_f2_2317(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0) {
long long b0;
double v0;
double v1;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f2_1729(gea_this);
return (gea_body_fn_decl_f2_2105(gea_this, v0, v1, (b0)));
}
double gea_body_fn_decl_f2_2338(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0) {
long long b0;
double v0;
double v1;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f2_1729(gea_this);
return (gea_body_fn_decl_f2_2144(gea_this, v0, v1, (b0)));
}
double gea_body_fn_decl_f2_2359(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0) {
long long b0;
double v0;
double v1;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f2_1729(gea_this);
return (gea_body_fn_decl_f2_2183(gea_this, v0, v1, (b0)));
}
long long gea_body_fn_decl_f2_2380(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0) {
long long b0;
double b1;
double b2;
long long v7;
b0 = gea_arg_0;
b1 = (gea_this->selectedBank);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f2_1729(gea_this));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v7 = gea_body_fn_decl_f2_2027(gea_this, (b1), (b2), (b0));
if (!((v7) == 0LL)) goto block3;
return (0);
block3:
{
long long v1;
double b3;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f2_2183(gea_this, (b1), (b2), (b0)));
if (!((b3) >= (0))) goto block8;
{
bool v0;
v0 = ((b3) <= (0.4));
if (!(v0)) goto block8;
v1 = (1);
goto block9;
}
block8:
v1 = (0);
block9:
return v1;
}
}
void gea_body_fn_decl_f2_2534(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0, double gea_arg_1) {
double b0;
b0 = (gea_body_fn_decl_f4_16((gea_arg_1)));
if (!((gea_arg_0) == (0))) goto block2;
{
double v7;
v7 = std::fabs(static_cast<double>(((gea_this->depth) - (b0))));
if (!(v7 < (0.000001))) goto block5;
return;
block5:
gea_this->depth = (b0);
goto block6;
}
block2:
if (!((gea_arg_0) == (1))) goto block8;
{
double v15;
v15 = std::fabs(static_cast<double>(((gea_this->gate) - (b0))));
if (!(v15 < (0.000001))) goto block11;
return;
block11:
gea_this->gate = (b0);
goto block6;
}
block8:
if (!((gea_arg_0) == (2))) goto block14;
{
double v23;
v23 = std::fabs(static_cast<double>(((gea_this->mix) - (b0))));
if (!(v23 < (0.000001))) goto block17;
return;
block17:
gea_this->mix = (b0);
goto block6;
}
block14:
if (!((gea_arg_0) == (3))) goto block20;
{
double v31;
v31 = std::fabs(static_cast<double>(((gea_this->swing) - (b0))));
if (!(v31 < (0.000001))) goto block23;
return;
block23:
gea_this->swing = (b0);
goto block6;
}
block20:
return;
block6:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1522(gea_this);
return;
}
double gea_body_fn_decl_f2_2689(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
return (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_this->depth) * (100))))));
block3:
if (!((gea_arg_0) == (1))) goto block6;
return (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product(((0.01) + (gea::float64Product((gea_this->gate) * (0.99)))) * (100))))));
block6:
if (!((gea_arg_0) == (2))) goto block9;
return (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_this->mix) * (100))))));
block9:
if (!((gea_arg_0) == (3))) goto block12;
return (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_this->swing) * (100))))));
block12:
return (0);
}
void gea_body_fn_decl_f2_2770(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0, double gea_arg_1) {
long long b0;
double b1;
b0 = gea_arg_0;
b1 = (gea_body_fn_decl_f4_16((gea_arg_1)));
if (!(((b0)) == 100LL)) goto block2;
{
long long v0;
if (!((b1) >= (0.5))) goto block4;
v0 = (1);
goto block5;
block4:
v0 = (0);
block5:
{
long long b2;
b2 = v0;
if (!((gea_this->bypass) != (b2))) goto block9;
gea_this->bypass = (b2);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_this);
goto block9;
}
}
block2:
if (!(((b0)) == 102LL)) goto block11;
{
double b3;
double v22;
b3 = ((30) + (gea::float64Product((b1) * (270))));
v22 = std::fabs(static_cast<double>(((gea_this->internalBpm) - (b3))));
if (!(v22 > (0.0001))) goto block9;
gea_this->internalBpm = (b3);
if (!((gea_this->hostSyncActive) == (0))) goto block17;
gea_this->effectiveBpm = (b3);
block17:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_this);
goto block9;
}
block11:
if (!(((b0)) == 101LL)) goto block20;
{
long long v1;
if (!((b1) >= (0.5))) goto block22;
v1 = (1);
goto block23;
block22:
v1 = (0);
block23:
{
long long b4;
b4 = v1;
if (!((gea_this->syncEnabled) != (b4))) goto block9;
gea_this->syncEnabled = (b4);
if (!(((b4)) == 0LL)) goto block29;
gea_this->hostSyncActive = (0);
gea_this->effectiveBpm = (gea_this->internalBpm);
block29:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_this);
goto block9;
}
}
block20:
if (!(((b0)) == 103LL)) goto block32;
{
double v44;
double b5;
v44 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((14)) - (1))))));
b5 = (gea_body_fn_decl_f4_40(v44, (0), (static_cast<long long>((14)) - (1))));
if (!((gea_this->divisionIndex) != (b5))) goto block9;
gea_this->divisionIndex = (b5);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_this);
goto block9;
}
block32:
if (!(((b0)) == 104LL)) goto block38;
{
double v57;
double b6;
v57 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>(((1) + (gea::float64Product((b1) * (static_cast<long long>((32)) - (1)))))));
b6 = (gea_body_fn_decl_f4_40(v57, (1), (32)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1643(gea_this, (b6));
goto block9;
}
block38:
if (!(((b0)) == 110LL)) goto block41;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_2534(gea_this, (3), (b1));
goto block9;
block41:
if (!(((b0)) == 105LL)) goto block44;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_2534(gea_this, (1), (b1));
goto block9;
block44:
if (!(((b0)) == 109LL)) goto block47;
{
double v71;
double b7;
v71 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((4)) - (1))))));
b7 = (gea_body_fn_decl_f4_40(v71, (0), (static_cast<long long>((4)) - (1))));
if (!((gea_this->shapeId) != (b7))) goto block9;
gea_this->shapeId = (b7);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_this);
goto block9;
}
block47:
if (!(((b0)) == 108LL)) goto block53;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_2534(gea_this, (0), (b1));
goto block9;
block53:
if (!(((b0)) == 111LL)) goto block56;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_2534(gea_this, (2), (b1));
goto block9;
block56:
if (!(((b0)) == 113LL)) goto block59;
{
double v89;
double b8;
v89 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((4)) - (1))))));
b8 = (gea_body_fn_decl_f4_40(v89, (0), (static_cast<long long>((4)) - (1))));
if (!((gea_this->stereoMode) != (b8))) goto block9;
gea_this->stereoMode = (b8);
if (!((b8) != (3))) goto block65;
gea_this->editingChannel = (0);
block65:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_this);
goto block9;
}
block59:
if (!(((b0)) == 115LL)) goto block68;
{
long long v2;
if (!((b1) >= (0.5))) goto block70;
v2 = (1);
goto block71;
block70:
v2 = (0);
block71:
{
long long b9;
b9 = v2;
if (!((gea_this->selectedBank) != (b9))) goto block9;
gea_this->selectedBank = (b9);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_this);
goto block9;
}
}
block68:
if (!(((b0)) == 116LL)) goto block77;
{
double v111;
double b10;
v111 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((6)) - (1))))));
b10 = (gea_body_fn_decl_f4_40(v111, (0), (static_cast<long long>((6)) - (1))));
if (!((gea_this->chainMode) != (b10))) goto block9;
gea_this->chainMode = (b10);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_this);
goto block9;
}
block77:
if (!(((b0)) == 117LL)) goto block83;
{
long long v3;
if (!((b1) >= (0.5))) goto block85;
v3 = (1);
goto block86;
block85:
v3 = (0);
block86:
{
long long b11;
b11 = v3;
if (!((gea_this->quantize) != (b11))) goto block9;
gea_this->quantize = (b11);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_this);
goto block9;
}
}
block83:
if (!(((b0)) == 118LL)) goto block9;
{
double v131;
double b12;
v131 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((16)) - (1))))));
b12 = (gea_body_fn_decl_f4_40(v131, (0), (static_cast<long long>((16)) - (1))));
if (!((gea_this->presetIndex) != (b12))) goto block9;
gea_this->presetIndex = (b12);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_this);
}
block9:
return;
}
void gea_body_fn_decl_f2_3374(const gea::Ref<gea_class_decl_f2_654>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9) {
long long v0;
long long b0;
long long b1;
long long b2;
long long b3;
long long b4;
b0 = gea_arg_0;
b1 = gea_arg_3;
b2 = gea_arg_4;
b3 = gea_arg_5;
b4 = gea_arg_6;
if (!(((b0)) < 0LL)) goto block2;
v0 = (0);
goto block3;
block2:
v0 = (gea::integerRemainder((b0), (32)));
block3:
{
long long v1;
long long b5;
double b6;
double b7;
b5 = v0;
b6 = (gea_body_fn_decl_f4_16((gea_arg_1)));
b7 = (gea_body_fn_decl_f4_16((gea_arg_2)));
if (!(((b1)) != 0LL)) goto block5;
v1 = (1);
goto block6;
block5:
v1 = (0);
block6:
{
long long v3;
long long b8;
b8 = v1;
if (!(((b2)) >= 0LL)) goto block8;
{
long long v2;
if (!(((b2)) != 0LL)) goto block10;
v2 = (1);
goto block11;
block10:
v2 = (0);
block11:
v3 = v2;
goto block12;
}
block8:
v3 = (-(1));
block12:
{
long long v4;
long long b9;
b9 = v3;
if (!(((b3)) != 0LL)) goto block14;
v4 = (1);
goto block15;
block14:
v4 = (0);
block15:
{
long long v5;
long long b10;
b10 = v4;
if (!(((b4)) != 0LL)) goto block17;
v5 = (1);
goto block18;
block17:
v5 = (0);
block18:
{
long long b11;
double b12;
double b13;
double b14;
bool b15;
bool b16;
bool b17;
b11 = v5;
b12 = (gea_body_fn_decl_f4_40((gea_arg_7), (30), (300)));
b13 = (gea_body_fn_decl_f4_16((gea_arg_8)));
b14 = (gea_body_fn_decl_f4_16((gea_arg_9)));
b15 = (false);
b16 = (false);
b17 = (false);
if ((gea_this->playingBank) != (b8)) goto block22;
{
bool v6;
v6 = ((gea_this->pendingBank) != (b9));
if (!(v6)) goto block24;
}
block22:
gea_this->playingBank = (b8);
gea_this->pendingBank = (b9);
b15 = (true);
b17 = (true);
block24:
if ((gea_this->hostSyncActive) != (b10)) goto block28;
{
bool v7;
double v51;
v51 = std::fabs(static_cast<double>(((gea_this->effectiveBpm) - (b12))));
v7 = (v51 > (0.05));
if (!(v7)) goto block30;
}
block28:
gea_this->hostSyncActive = (b10);
gea_this->effectiveBpm = (b12);
b16 = (true);
block30:
if (!((gea_this->isPlaying) != (b11))) goto block33;
gea_this->isPlaying = (b11);
b16 = (true);
b17 = (true);
block33:
{
bool v8;
bool v61;
v61 = (gea_this->playheadStep) != (b5);
if (!(v61)) goto block35;
v8 = v61;
goto block36;
block35:
{
double v65;
v65 = std::fabs(static_cast<double>(((gea_this->stepPhase) - (b6))));
v8 = (v65 > (0.015));
}
block36:
{
bool v9;
if (!(v8)) goto block38;
v9 = v8;
goto block39;
block38:
{
double v70;
v70 = std::fabs(static_cast<double>(((gea_this->cycleProgress) - (b7))));
v9 = (v70 > (0.008));
}
block39:
{
bool v10;
if (!(v9)) goto block41;
v10 = v9;
goto block42;
block41:
{
double v75;
v75 = std::fabs(static_cast<double>(((gea_this->envL) - (b13))));
v10 = (v75 > (0.015));
}
block42:
if (v10) goto block46;
{
bool v11;
double v80;
v80 = std::fabs(static_cast<double>(((gea_this->envR) - (b14))));
v11 = (v80 > (0.015));
if (!(v11)) goto block48;
}
block46:
gea_this->playheadStep = (b5);
gea_this->stepPhase = (b6);
gea_this->cycleProgress = (b7);
gea_this->envL = (b13);
gea_this->envR = (b14);
b17 = (true);
block48:
if (!(b15)) goto block51;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_this);
block51:
if (!(b16)) goto block54;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_this);
block54:
if (!(b17)) goto block57;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1582(gea_this);
block57:
return;
}
}
}
}
}
}
}
}
}
long long gea_body_fn_decl_f1_37(double gea_arg_0) {
double v1;
long long b0;
v1 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_0)));
b0 = (gea::bitwiseOr(v1, (0)));
if (!(((b0)) < 1LL)) goto block3;
return (1);
block3:
if (!(((b0)) > 32LL)) goto block6;
return (32);
block6:
return (b0);
}
void gea_body_fn_decl_f1_129(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, long long gea_arg_6) {
long long v0;
double v1;
long long b10;
long long b11;
long long b12;
long long b5;
long long v9;
uint8_t* gea_dense_4;
std::size_t gea_dense_extent_4;
double* gea_dense_5;
std::size_t gea_dense_extent_5;
uint8_t* gea_dense_6;
std::size_t gea_dense_extent_6;
double* gea_dense_7;
std::size_t gea_dense_extent_7;
bool gea_dense_ok_1;
long long b9;
long long v14;
double b8;
long long b7;
double b6;
long long v41;
b10 = gea_arg_5;
b11 = gea_arg_6;
b12 = (gea_body_fn_decl_f1_37((b11)));
b5 = (0);
v9 = b10;
gea_dense_extent_4 = gea_arg_0->size();
gea_dense_4 = gea_dense_extent_4 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_extent_5 = gea_arg_3->size();
gea_dense_5 = gea_dense_extent_5 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_extent_6 = gea_arg_2->size();
gea_dense_6 = gea_dense_extent_6 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_extent_7 = gea_arg_4->size();
gea_dense_7 = gea_dense_extent_7 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_1 = true;
block1:
if (!(((b5)) < 32LL)) goto block5;
b9 = (v9 + (b5));
v14 = b9;
if (!((((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b9)) < gea_dense_extent_4) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_4, static_cast<std::size_t>((b9))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b9)))))) != 0LL)) goto block7;
v0 = (1);
goto block8;
block7:
v0 = (0);
block8:
if (GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>(v14) < gea_dense_extent_4)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_4, static_cast<std::size_t>(v14), v0); else gea_arg_0->setElementIntegerAtIndex(v14, v0);
b8 = ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b9)) < gea_dense_extent_5) ? gea_dense_5[static_cast<std::size_t>((b9))] : gea_arg_3->elementAtIndex((b9))));
if (!((b8) < (0))) goto block10;
b8 = (0);
goto block11;
block10:
if (!((b8) > (1))) goto block11;
b8 = (1);
block11:
if (GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b9)) < gea_dense_extent_5)) gea::TypedArray<double>::writeInBounds(gea_dense_5, static_cast<std::size_t>((b9)), (b8)); else gea_arg_3->setElementAtIndex((b9), (b8));
b7 = (gea::integerBitwiseOr(((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b9)) < gea_dense_extent_6) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_6, static_cast<std::size_t>((b9))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b9))))), (0)));
if (!(((b7)) < 1LL)) goto block16;
b7 = (1);
goto block17;
block16:
if (!(((b7)) > 4LL)) goto block17;
b7 = (4);
block17:
if (GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b9)) < gea_dense_extent_6)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_6, static_cast<std::size_t>((b9)), (b7)); else gea_arg_2->setElementIntegerAtIndex((b9), (b7));
b6 = ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b9)) < gea_dense_extent_7) ? gea_dense_7[static_cast<std::size_t>((b9))] : gea_arg_4->elementAtIndex((b9))));
if ((b6) >= (0)) goto block21;
goto block22;
block2:
b5 = ((b5) + 1);
goto block1;
block21:
v41 = b9;
if (!((b6) < (0.01))) goto block24;
v1 = (0.01);
goto block25;
block24:
{
double v2;
if (!((b6) > (1))) goto block27;
v2 = (1);
goto block28;
block27:
v2 = (b6);
block28:
v1 = v2;
}
block25:
if (GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>(v41) < gea_dense_extent_7)) gea::TypedArray<double>::writeInBounds(gea_dense_7, static_cast<std::size_t>(v41), v1); else gea_arg_4->setElementAtIndex(v41, v1);
goto block2;
block22:
if (GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b9)) < gea_dense_extent_7)) gea::TypedArray<double>::writeIntegerInBounds(gea_dense_7, static_cast<std::size_t>((b9)), (-(1))); else gea_arg_4->setElementIntegerAtIndex((b9), (-(1)));
goto block2;
block5:
{
bool v3;
bool v4;
bool v5;
bool v6;
long long b0;
long long v49;
long long v50;
uint8_t* gea_dense_0;
std::size_t gea_dense_extent_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
uint8_t* gea_dense_2;
std::size_t gea_dense_extent_2;
double* gea_dense_3;
std::size_t gea_dense_extent_3;
bool gea_dense_ok_0;
long long b4;
double v63;
gea::Divisor gea_divisor_41;
double b3;
bool v68;
b0 = (0);
v49 = b12;
v50 = b10;
gea_dense_extent_0 = gea_arg_1->size();
gea_dense_0 = gea_dense_extent_0 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_extent_1 = gea_arg_0->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_extent_2 = gea_arg_2->size();
gea_dense_2 = gea_dense_extent_2 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_extent_3 = gea_arg_4->size();
gea_dense_3 = gea_dense_extent_3 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_0 = true;
block30:
if (!((b0) < v49)) goto block34;
b4 = (v50 + (b0));
if ((((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b4)) < gea_dense_extent_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_1->elementIntegerAtIndex((b4)))))) != 0LL) goto block35;
block31:
b0 = ((b0) + 1);
goto block30;
block35:
v63 = gea::remainderBy(((b0) + (1)), gea::preparedDivisor(gea_divisor_41, (b12)));
b3 = ((b10) + v63);
v68 = (((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b4)) < gea_dense_extent_1) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b4)))))) != 0LL;
if (!(v68)) goto block39;
v3 = ((((GEA_LIKELY(gea_dense_ok_0 && gea::denseCheckedIndex((b3), gea_dense_extent_1)) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b3))) : static_cast<long long>(gea_arg_0->elementAt((b3)))))) != 0LL);
goto block40;
block39:
v3 = v68;
block40:
if (!(v3)) goto block42;
v4 = ((((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b4)) < gea_dense_extent_2) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b4)))))) == 1LL);
goto block43;
block42:
v4 = v3;
block43:
if (!(v4)) goto block45;
v5 = ((((GEA_LIKELY(gea_dense_ok_0 && gea::denseCheckedIndex((b3), gea_dense_extent_2)) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b3))) : static_cast<long long>(gea_arg_2->elementAt((b3)))))) == 1LL);
goto block46;
block45:
v5 = v4;
block46:
{
bool b1;
b1 = v5;
if (!(!(b1))) goto block48;
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b4)) < gea_dense_extent_0)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b4)), (0)); else gea_arg_1->setElementIntegerAtIndex((b4), (0));
goto block31;
block48:
if (!(((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b4)) < gea_dense_extent_3) ? gea_dense_3[static_cast<std::size_t>((b4))] : gea_arg_4->elementAtIndex((b4)))) >= (0))) goto block31;
v6 = (((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b4)) < gea_dense_extent_3) ? gea_dense_3[static_cast<std::size_t>((b4))] : gea_arg_4->elementAtIndex((b4)))) <= (0.4));
if (!(v6)) goto block31;
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b4)) < gea_dense_extent_3)) gea::TypedArray<double>::writeIntegerInBounds(gea_dense_3, static_cast<std::size_t>((b4)), (-(1))); else gea_arg_4->setElementIntegerAtIndex((b4), (-(1)));
goto block31;
}
block34:
return;
}
}
double gea_body_fn_decl_f1_437(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9) {
long long b0;
long long b1;
long long b2;
long long b3;
long long b4;
b0 = gea_arg_5;
b1 = gea_arg_6;
b2 = gea_arg_7;
b3 = gea_arg_8;
b4 = (gea_body_fn_decl_f1_37((b1)));
if (((b2)) < 0LL) goto block4;
{
bool v0;
v0 = (((b2)) >= 32LL);
if (v0) goto block4;
{
long long v1;
double b5;
long long b6;
b5 = (0);
b6 = ((b0) + (b2));
if (!(((b3)) != 0LL)) goto block8;
v1 = (1);
goto block9;
block8:
v1 = (0);
block9:
{
long long b7;
b7 = v1;
gea_arg_0->setElementIntegerAtIndex((b6), (b7));
if (!(((b7)) == 0LL)) goto block11;
gea_arg_1->setElementIntegerAtIndex((b6), (0));
b5 = (gea_body_fn_decl_f1_72(gea_arg_9, (b5), (b2)));
if (!((b2) < (b4))) goto block18;
{
double v29;
gea::Divisor gea_divisor_11;
double b8;
double b9;
v29 = gea::remainderBy((((b2) - (1)) + (b4)), gea::preparedDivisor(gea_divisor_11, (b4)));
b8 = v29;
b9 = ((b0) + (b8));
if (!(((gea_arg_1->elementAt((b9)))) != 0LL)) goto block18;
gea_arg_1->setElementIntegerAtIndex((b9), (0));
b5 = (gea_body_fn_decl_f1_72(gea_arg_9, (b5), (b8)));
goto block18;
}
block11:
b5 = (gea_body_fn_decl_f1_72(gea_arg_9, (b5), (b2)));
block18:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b0), (b4));
return (b5);
}
}
}
block4:
return (0);
}
double gea_body_fn_decl_f1_628(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_8) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_5;
b1 = gea_arg_7;
b2 = (gea_body_fn_decl_f1_37((gea_arg_6)));
if (((b1)) < 0LL) goto block4;
{
bool v0;
v0 = ((b1) >= (b2));
if (v0) goto block4;
{
long long v1;
long long b3;
long long b4;
double b5;
b3 = ((b0) + (b1));
b4 = (gea_arg_0->elementIntegerAtIndex((b3)));
b5 = (gea_arg_3->elementAtIndex((b3)));
if (!(((b4)) == 0LL)) goto block8;
v1 = (0);
goto block9;
block8:
{
long long v2;
if (!((b5) >= (0.94))) goto block11;
v2 = (2);
goto block12;
block11:
v2 = (1);
block12:
v1 = v2;
}
block9:
{
long long b6;
long long b7;
b6 = v1;
b7 = (gea::integerRemainder(((b6) + (1)), (3)));
if (!(((b7)) == 0LL)) goto block15;
return (gea_body_fn_decl_f1_437(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, (b0), (b2), (b1), (0), gea_arg_8));
block15:
{
double v3;
long long v32;
gea_arg_0->setElementIntegerAtIndex((b3), (1));
v32 = b3;
if (!(((b7)) == 2LL)) goto block17;
v3 = (1);
goto block18;
block17:
v3 = (0.85);
block18:
gea_arg_3->setElementAtIndex(v32, v3);
gea_body_fn_decl_f1_129(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, (b0), (b2));
return (gea_body_fn_decl_f1_72(gea_arg_8, (0), (b1)));
}
}
}
}
block4:
return (0);
}
double gea_body_fn_decl_f1_798(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_5;
b1 = gea_arg_7;
b2 = gea_arg_8;
b3 = (gea_body_fn_decl_f1_37((gea_arg_6)));
if (((b1)) < 0LL) goto block4;
{
bool v0;
v0 = ((b1) >= (b3));
if (v0) goto block4;
{
double b4;
long long b5;
double v16;
gea::Divisor gea_divisor_10;
double b6;
double b7;
b4 = (0);
b5 = ((b0) + (b1));
v16 = gea::remainderBy(((b1) + (1)), gea::preparedDivisor(gea_divisor_10, (b3)));
b6 = v16;
b7 = ((b0) + (b6));
if (!(((b2)) == 0LL)) goto block9;
gea_arg_1->setElementIntegerAtIndex((b5), (0));
b4 = (gea_body_fn_decl_f1_72(gea_arg_9, (b4), (b1)));
gea_body_fn_decl_f1_129(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, (b0), (b3));
return (b4);
block9:
gea_arg_0->setElementIntegerAtIndex((b5), (1));
gea_arg_2->setElementIntegerAtIndex((b5), (1));
gea_arg_1->setElementIntegerAtIndex((b5), (1));
if (!((gea_arg_4->elementAtIndex((b5))) >= (0))) goto block15;
{
bool v1;
v1 = ((gea_arg_4->elementAtIndex((b5))) <= (0.4));
if (!(v1)) goto block15;
gea_arg_4->setElementIntegerAtIndex((b5), (-(1)));
}
block15:
b4 = (gea_body_fn_decl_f1_72(gea_arg_9, (b4), (b1)));
if (!((b6) != (b1))) goto block18;
{
bool v2;
bool v48;
v48 = ((gea_arg_0->elementAt((b7)))) == 0LL;
if (!(v48)) goto block20;
v2 = v48;
goto block21;
block20:
v2 = (((gea_arg_2->elementIntegerAtIndex((b7)))) != 1LL);
block21:
{
bool b8;
b8 = v2;
gea_arg_0->setElementIntegerAtIndex((b7), (1));
gea_arg_2->setElementIntegerAtIndex((b7), (1));
if (!(b8)) goto block18;
b4 = (gea_body_fn_decl_f1_72(gea_arg_9, (b4), (b6)));
}
}
block18:
gea_body_fn_decl_f1_129(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, (b0), (b3));
return (b4);
}
}
block4:
return (0);
}
double gea_body_fn_decl_f1_1042(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_5;
b1 = gea_arg_7;
b2 = gea_arg_8;
b3 = (gea_body_fn_decl_f1_37((gea_arg_6)));
if (((b1)) < 0LL) goto block4;
{
bool v0;
v0 = ((b1) >= (b3));
if (v0) goto block4;
{
long long b4;
b4 = ((b0) + (b1));
if (!(((b2)) != 0LL)) goto block8;
gea_arg_0->setElementIntegerAtIndex((b4), (1));
gea_arg_1->setElementIntegerAtIndex((b4), (0));
gea_arg_4->setElementAtIndex((b4), (0.25));
goto block9;
block8:
if (!((gea_arg_4->elementAtIndex((b4))) >= (0))) goto block9;
{
bool v1;
v1 = ((gea_arg_4->elementAtIndex((b4))) <= (0.4));
if (!(v1)) goto block9;
gea_arg_4->setElementIntegerAtIndex((b4), (-(1)));
}
block9:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b0), (b3));
return (gea_body_fn_decl_f1_72(std::move(gea_arg_9), (0), (b1)));
}
}
block4:
return (0);
}
double gea_body_fn_decl_f1_1179(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_5;
b1 = gea_arg_7;
b2 = gea_arg_8;
b3 = (gea_body_fn_decl_f1_37((gea_arg_6)));
if (((b1)) < 0LL) goto block4;
{
bool v0;
v0 = (((b1)) >= 32LL);
if (v0) goto block4;
{
double v9;
long long b4;
v9 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((b2)));
b4 = (gea::bitwiseOr(v9, (0)));
if (!(((b4)) < 1LL)) goto block8;
b4 = (1);
goto block9;
block8:
if (!(((b4)) > 4LL)) goto block9;
b4 = (4);
block9:
{
double b5;
long long b6;
b5 = (0);
b6 = ((b0) + (b1));
gea_arg_2->setElementIntegerAtIndex((b6), (b4));
if (!(((b4)) > 1LL)) goto block15;
gea_arg_1->setElementIntegerAtIndex((b6), (0));
block15:
b5 = (gea_body_fn_decl_f1_72(gea_arg_9, (b5), (b1)));
if (!(((b4)) > 1LL)) goto block21;
{
bool v1;
v1 = ((b1) < (b3));
if (!(v1)) goto block21;
{
double v36;
gea::Divisor gea_divisor_11;
double b7;
double b8;
v36 = gea::remainderBy((((b1) - (1)) + (b3)), gea::preparedDivisor(gea_divisor_11, (b3)));
b7 = v36;
b8 = ((b0) + (b7));
if (!(((gea_arg_1->elementAt((b8)))) != 0LL)) goto block21;
gea_arg_1->setElementIntegerAtIndex((b8), (0));
b5 = (gea_body_fn_decl_f1_72(gea_arg_9, (b5), (b7)));
}
}
block21:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b0), (b3));
return (b5);
}
}
}
block4:
return (0);
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f8_360(const gea::Ref<gea_class_decl_f8_357>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((4)))));
}
long long gea_body_fn_decl_f8_368_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& , double gea_arg_0, double gea_arg_1, const gea::Ref<gea_class_decl_f2_654>& gea_arg_2) {
bool v8;
v8 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (216), (12), (26), (30));
if (!(v8)) goto block3;
return (1);
block3:
{
bool v11;
v11 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (434), (12), (26), (30));
if (!(v11)) goto block6;
return (2);
block6:
{
bool v14;
v14 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (492), (12), (54), (30));
if (!(v14)) goto block9;
return (3);
block9:
{
bool v17;
v17 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (550), (12), (54), (30));
if (!(v17)) goto block12;
return (4);
block12:
{
bool v20;
v20 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (616), (12), (86), (30));
if (!(v20)) goto block15;
return (5);
block15:
{
bool v23;
v23 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (710), (12), (54), (30));
if (!(v23)) goto block18;
return (6);
block18:
{
bool v26;
v26 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (776), (12), (104), (30));
if (!(v26)) goto block21;
return (7);
block21:
{
bool v29;
v29 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (176), (76), (80), (24));
if (!(v29)) goto block24;
return (8);
block24:
{
bool v32;
v32 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (34), (106), (112), (40));
if (!(v32)) goto block27;
return (9);
block27:
{
bool v35;
v35 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (154), (106), (102), (40));
if (!(v35)) goto block30;
return (10);
block30:
{
bool v38;
v38 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (154), (160), (28), (28));
if (!(v38)) goto block33;
return (11);
block33:
{
bool v41;
v41 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (226), (160), (28), (28));
if (!(v41)) goto block36;
return (12);
block36:
{
long long b0;
double v42;
double v43;
b0 = (0);
v42 = gea_arg_0;
v43 = gea_arg_1;
block37:
if (!(((b0)) < 4LL)) goto block41;
{
long long v47;
bool v48;
v47 = gea_body_fn_decl_f9_882((b0));
v48 = gea_body_fn_decl_f4_122(v42, v43, v47, (146), (38));
if (v48) goto block42;
b0 = ((b0) + 1);
goto block37;
block42:
return ((100) + (b0));
}
block41:
{
bool v55;
v55 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (336), (224), (56), (20));
if (!(v55)) goto block47;
return (13);
block47:
{
bool v58;
v58 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (396), (224), (56), (20));
if (!(v58)) goto block50;
return (14);
block50:
if (!((gea_arg_2->stereoMode) == (3))) goto block53;
{
bool v63;
v63 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (462), (224), (30), (20));
if (!(v63)) goto block56;
return (15);
block56:
{
bool v66;
v66 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (496), (224), (30), (20));
if (!(v66)) goto block53;
return (16);
}
}
block53:
{
bool v69;
v69 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (540), (224), (128), (20));
if (!(v69)) goto block62;
return (17);
block62:
{
bool v72;
v72 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (678), (224), (104), (20));
if (!(v72)) goto block65;
return (18);
block65:
{
long long b12;
double b13;
long long b4;
long long v75;
double v76;
if (!(static_cast<bool>(gea_arg_2))) gea::host::throwGetPropertyOfNullish<void>();
b12 = (gea_body_fn_decl_f2_1712(gea_arg_2));
if (!(static_cast<bool>(gea_arg_2))) gea::host::throwGetPropertyOfNullish<void>();
b13 = (gea_body_fn_decl_f2_1634(gea_arg_2));
b4 = (0);
v75 = b12;
v76 = b13;
block66:
if (!(((b4)) < 16LL)) goto block70;
{
long long b11;
b11 = (v75 + (b4));
if (!((b11) >= gea::integerBoundGreaterEqual(v76))) goto block73;
block67:
b4 = ((b4) + 1);
goto block66;
block73:
{
bool v0;
double b10;
bool v89;
b10 = (gea_body_fn_decl_f9_913((b4)));
v89 = (b4) < (static_cast<long long>((16)) - (1));
if (!(v89)) goto block75;
v0 = (((b11) + (1)) < gea::integerBoundLess((b13)));
goto block76;
block75:
v0 = v89;
block76:
{
bool v1;
bool b9;
bool v96;
b9 = v0;
v96 = (b4) == (static_cast<long long>((16)) - (1));
if (!(v96)) goto block78;
v1 = (((b12)) == 0LL);
goto block79;
block78:
v1 = v96;
block79:
{
bool v2;
if (!(v1)) goto block81;
v2 = ((b13) > (16));
goto block82;
block81:
v2 = v1;
block82:
{
bool v3;
bool b7;
bool b8;
bool v105;
b7 = v2;
b8 = ((b11) == ((b13) - (1)));
v105 = b9;
if (!(v105)) goto block84;
v3 = v105;
goto block85;
block84:
v3 = (b7);
block85:
if (v3) goto block89;
{
bool v4;
v4 = (b8);
if (!(v4)) goto block67;
}
block89:
{
long long v5;
double b6;
b6 = (((b10) + (44.5)) - (2));
if (!(b9)) goto block93;
v5 = (static_cast<long long>((8)) + (4));
goto block94;
block93:
v5 = (12);
block94:
{
long long b5;
bool v119;
b5 = v5;
v119 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (b6), (static_cast<long long>((256)) + (14)), (b5), (static_cast<long long>((98)) - (38)));
if (!(v119)) goto block67;
return ((300) + (b4));
}
}
}
}
}
}
}
block70:
{
long long b1;
long long v122;
double v123;
b1 = (0);
v122 = b12;
v123 = b13;
block98:
if (!(((b1)) < 16LL)) goto block102;
{
long long b3;
b3 = (v122 + (b1));
if (!((b3) >= gea::integerBoundGreaterEqual(v123))) goto block105;
block99:
b1 = ((b1) + 1);
goto block98;
block105:
{
double b2;
bool v141;
b2 = (gea_body_fn_decl_f9_913((b1)));
v141 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), ((b2) + (2)), ((static_cast<long long>((256)) + (98)) - (22)), ((44.5) - (4)), (20));
if (!(v141)) goto block108;
return ((400) + (b1));
block108:
{
bool v147;
v147 = gea_body_fn_decl_f4_70((gea_arg_0), (gea_arg_1), (b2), (256), (44.5), (98));
if (!(v147)) goto block99;
return ((200) + (b1));
}
}
}
block102:
return (0);
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
long long gea_body_fn_decl_f8_368(const gea::Ref<gea_class_decl_f8_357>& gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f2_654> gea_arg_2) {
return gea_body_fn_decl_f8_368_stable_borrow(gea_this, std::move(gea_arg_0), std::move(gea_arg_1), gea_arg_2);
}
void gea_body_fn_decl_f8_851_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, double gea_arg_1) {

if (!((gea_arg_1) <= (0))) goto block3;
return;
block3:
{
double v0;
double b7;
bool b8;
b7 = (gea_arg_0->selectedBank);
b8 = ((gea_arg_0->stereoMode) == (3));
if (!(b8)) goto block5;
v0 = (gea_arg_0->editingChannel);
goto block6;
block5:
v0 = (0);
block6:
{
double v1;
double b9;
b9 = v0;
if (!(b8)) goto block8;
v1 = (gea_arg_0->editingChannel);
goto block9;
block8:
v1 = (2);
block9:
{
double b10;
long long b0;
double v11;
double v12;
double v13;
double v14;
double v15;
double v16;
double v17;
double v18;
double v19;
double v20;
double v21;
bool v22;
double v23;
double v24;
b10 = v1;
b0 = (0);
v11 = gea_arg_1;
v12 = b7;
v13 = b9;
v14 = b7;
v15 = b9;
v16 = b7;
v17 = b9;
v18 = b7;
v19 = b9;
v20 = b7;
v21 = b9;
v22 = b8;
v23 = b7;
v24 = b10;
block10:
if (!((b0) < gea::integerBoundLess(v11))) goto block14;
{
long long b1;
long long b2;
long long b3;
long long b4;
double b5;
double b6;
b1 = (gea_this->modScratch->elementIntegerAtIndex((b0)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f2_2027(gea_arg_0, v12, v13, (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f2_2066(gea_arg_0, v14, v15, (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f2_2105(gea_arg_0, v16, v17, (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b5 = (gea_body_fn_decl_f2_2144(gea_arg_0, v18, v19, (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b6 = (gea_body_fn_decl_f2_2183(gea_arg_0, v20, v21, (b1)));
if (!(!v22)) goto block17;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1748(gea_arg_0, (b7), (1), (b1), (b2), (b3), (b4), (b5), (b6));
block17:
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_317(gea_arg_0->events, v23, v24, (b1), (b2), (b3), (b4), (b5), (b6));
b0 = ((b0) + 1);
goto block10;
}
block14:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
return;
}
}
}
}
void gea_body_fn_decl_f8_851(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f8_851_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f8_1023_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, long long gea_arg_1) {
long long b0;
b0 = gea_arg_1;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = ((b0) >= gea::integerBoundGreaterEqual((gea_arg_0->activeLength)));
if (v0) goto block4;
{
long long v1;
double b1;
double b2;
long long b3;
long long v15;
b1 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f2_1729(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f2_981(gea_arg_0, (b1), (b2)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v15 = gea_body_fn_decl_f2_2066(gea_arg_0, (b1), (b2), (b0));
if (!((v15) != 0LL)) goto block8;
v1 = (0);
goto block9;
block8:
v1 = (1);
block9:
{
long long b4;
double b5;
b4 = v1;
b5 = (gea_body_fn_decl_f1_798((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b3), (gea_arg_0->activeLength), (b0), (b4), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_851_stable_borrow(gea_this, gea_arg_0, (b5));
return;
}
}
}
block4:
return;
}
void gea_body_fn_decl_f8_1023(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, long long gea_arg_1) {
return gea_body_fn_decl_f8_1023_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f8_1130_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, long long gea_arg_1) {
long long b0;
b0 = gea_arg_1;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = ((b0) >= gea::integerBoundGreaterEqual((gea_arg_0->activeLength)));
if (v0) goto block4;
{
bool v1;
double b1;
double b2;
long long b3;
long long b4;
double b5;
bool v23;
b1 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f2_1729(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f2_981(gea_arg_0, (b1), (b2)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f2_2027(gea_arg_0, (b1), (b2), (b0)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b5 = (gea_body_fn_decl_f2_2183(gea_arg_0, (b1), (b2), (b0)));
v23 = ((b4)) != 0LL;
if (!(v23)) goto block8;
v1 = ((b5) >= (0));
goto block9;
block8:
v1 = v23;
block9:
{
bool v2;
if (!(v1)) goto block11;
v2 = ((b5) <= (0.4));
goto block12;
block11:
v2 = v1;
block12:
{
long long v3;
bool b6;
b6 = v2;
if (!(b6)) goto block14;
v3 = (0);
goto block15;
block14:
v3 = (1);
block15:
{
long long b7;
double b8;
b7 = v3;
b8 = (gea_body_fn_decl_f1_1042((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b3), (gea_arg_0->activeLength), (b0), (b7), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_851_stable_borrow(gea_this, gea_arg_0, (b8));
return;
}
}
}
}
}
block4:
return;
}
void gea_body_fn_decl_f8_1130(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, long long gea_arg_1) {
return gea_body_fn_decl_f8_1130_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f8_1270_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, long long gea_arg_1) {
long long b0;
b0 = gea_arg_1;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = ((b0) >= gea::integerBoundGreaterEqual((gea_arg_0->activeLength)));
if (v0) goto block4;
{
double b1;
double b2;
long long b3;
long long b4;
long long b5;
b1 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f2_1729(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f2_981(gea_arg_0, (b1), (b2)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f2_2105(gea_arg_0, (b1), (b2), (b0)));
b5 = ((gea::integerRemainder((b4), (4))) + (1));
if (!(((b5)) > 1LL)) goto block12;
{
bool v1;
v1 = (((gea_arg_0->stepEnabled->elementIntegerAtIndex(((b3) + (b0))))) == 0LL);
if (!(v1)) goto block12;
gea_arg_0->stepEnabled->setElementIntegerAtIndex(((b3) + (b0)), (1));
}
block12:
{
double b6;
b6 = (gea_body_fn_decl_f1_1179((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b3), (gea_arg_0->activeLength), (b0), (b5), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_851_stable_borrow(gea_this, gea_arg_0, (b6));
return;
}
}
}
block4:
return;
}
void gea_body_fn_decl_f8_1270(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, long long gea_arg_1) {
return gea_body_fn_decl_f8_1270_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f8_1412_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
double v0;
if (!((gea_arg_3).has_value())) goto block2;
v0 = ((*gea_arg_3));
goto block3;
block2:
v0 = (0);
block3:
{
double b0;
long long b1;
b0 = v0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f8_368_stable_borrow(gea_this, (gea_arg_1), (gea_arg_2), gea_arg_0));
gea_arg_0->pressedTarget = (b1);
gea_arg_0->hoverTarget = (b1);
if (!(((b1)) == 0LL)) goto block6;
return;
block6:
if (((b1)) == 1LL) goto block10;
{
bool v1;
v1 = (((b1)) == 2LL);
if (v1) goto block10;
if (((b1)) == 3LL) goto block19;
{
bool v3;
v3 = (((b1)) == 4LL);
if (v3) goto block19;
if (!(((b1)) == 5LL)) goto block27;
{
double b2;
b2 = (gea::remainder(((gea_arg_0->chainMode) + (1)), (6)));
gea_arg_0->chainMode = (b2);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_295(gea_arg_0->events, (116), ((b2) / (static_cast<long long>((6)) - (1))));
return;
}
block27:
if (!(((b1)) == 6LL)) goto block30;
{
long long v5;
if (!((gea_arg_0->quantize) != (0))) goto block32;
v5 = (0);
goto block33;
block32:
v5 = (1);
block33:
{
long long v6;
gea_arg_0->quantize = v5;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
if (!((gea_arg_0->quantize) != (0))) goto block35;
v6 = (1);
goto block36;
block35:
v6 = (0);
block36:
gea_body_fn_decl_f6_295(gea_arg_0->events, (117), v6);
return;
}
}
block30:
if (!(((b1)) == 7LL)) goto block39;
{
long long v7;
if (!((gea_arg_0->bypass) != (0))) goto block41;
v7 = (0);
goto block42;
block41:
v7 = (1);
block42:
{
long long v8;
gea_arg_0->bypass = v7;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
if (!((gea_arg_0->bypass) != (0))) goto block44;
v8 = (1);
goto block45;
block44:
v8 = (0);
block45:
gea_body_fn_decl_f6_295(gea_arg_0->events, (100), v8);
return;
}
}
block39:
if (!(((b1)) == 8LL)) goto block48;
{
long long v9;
if (!((gea_arg_0->syncEnabled) != (0))) goto block50;
v9 = (0);
goto block51;
block50:
v9 = (1);
block51:
gea_arg_0->syncEnabled = v9;
if (!((gea_arg_0->syncEnabled) == (0))) goto block54;
gea_arg_0->hostSyncActive = (0);
gea_arg_0->effectiveBpm = (gea_arg_0->internalBpm);
block54:
{
long long v10;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
if (!((gea_arg_0->syncEnabled) != (0))) goto block56;
v10 = (1);
goto block57;
block56:
v10 = (0);
block57:
gea_body_fn_decl_f6_295(gea_arg_0->events, (101), v10);
return;
}
}
block48:
if (!(((b1)) == 9LL)) goto block60;
if (!(((gea::bitwiseAnd((b0), (4)))) != 0LL)) goto block63;
{
long long b3;
b3 = (120);
gea_arg_0->internalBpm = (b3);
if (!((gea_arg_0->hostSyncActive) == (0))) goto block66;
gea_arg_0->effectiveBpm = (b3);
block66:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_295(gea_arg_0->events, (102), (static_cast<double>(((b3) - (30))) / static_cast<double>((270))));
return;
}
block63:
{
long long v11;
double b4;
b4 = (gea_body_fn_decl_f4_16((((gea_arg_0->internalBpm) - (30)) / (270))));
gea_arg_0->activeDragKnob = (100);
gea_arg_0->dragStartY = (gea_arg_2);
gea_arg_0->dragLastY = (gea_arg_2);
gea_arg_0->dragStartValue = (b4);
gea_arg_0->dragCurrentValue = (b4);
if (!(((gea::bitwiseAnd((b0), (1)))) != 0LL)) goto block68;
v11 = (1);
goto block69;
block68:
v11 = (0);
block69:
gea_arg_0->dragFineActive = v11;
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_235(gea_arg_0->events, (102));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_arg_0);
return;
}
block60:
if (!(((b1)) == 10LL)) goto block72;
{
long long v12;
if (!(((gea::bitwiseAnd((b0), (1)))) != 0LL)) goto block74;
v12 = (-(1));
goto block75;
block74:
v12 = (1);
block75:
{
long long b5;
double b6;
b5 = v12;
b6 = (gea::remainder((((gea_arg_0->divisionIndex) + (b5)) + (14)), (14)));
gea_arg_0->divisionIndex = (b6);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_295(gea_arg_0->events, (103), ((b6) / (static_cast<long long>((14)) - (1))));
return;
}
}
block72:
if (((b1)) == 11LL) goto block79;
{
bool v13;
v13 = (((b1)) == 12LL);
if (v13) goto block79;
if (!(((b1)) >= 100LL)) goto block99;
{
bool v16;
v16 = ((b1) < (static_cast<long long>((100)) + (4)));
if (!(v16)) goto block99;
{
long long b7;
long long b8;
b7 = ((b1) - (100));
b8 = (gea_body_fn_decl_f8_320((b7)));
if (!(((gea::bitwiseAnd((b0), (4)))) != 0LL)) goto block102;
{
double b9;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b9 = (gea_body_fn_decl_f2_2443(gea_arg_0, (b7)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_2534(gea_arg_0, (b7), (b9));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_295(gea_arg_0->events, (b8), (b9));
return;
}
block102:
{
long long v17;
double b10;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b10 = (gea_body_fn_decl_f2_2488(gea_arg_0, (b7)));
gea_arg_0->activeDragKnob = (b7);
gea_arg_0->dragStartY = (gea_arg_2);
gea_arg_0->dragLastY = (gea_arg_2);
gea_arg_0->dragStartValue = (b10);
gea_arg_0->dragCurrentValue = (b10);
if (!(((gea::bitwiseAnd((b0), (1)))) != 0LL)) goto block104;
v17 = (1);
goto block105;
block104:
v17 = (0);
block105:
gea_arg_0->dragFineActive = v17;
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_235(gea_arg_0->events, (b8));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1522(gea_arg_0);
return;
}
}
}
block99:
if (!(((b1)) == 13LL)) goto block108;
if (!((gea_arg_0->gridPage) != (0))) goto block111;
gea_arg_0->gridPage = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
block111:
return;
block108:
if (!(((b1)) == 14LL)) goto block114;
if (!((gea_arg_0->activeLength) > (16))) goto block120;
{
bool v18;
v18 = ((gea_arg_0->gridPage) != (1));
if (!(v18)) goto block120;
gea_arg_0->gridPage = (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
}
block120:
return;
block114:
if (!(((b1)) == 15LL)) goto block126;
{
bool v19;
v19 = ((gea_arg_0->stereoMode) == (3));
if (!(v19)) goto block126;
if (!((gea_arg_0->editingChannel) != (0))) goto block129;
gea_arg_0->editingChannel = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
block129:
return;
}
block126:
if (!(((b1)) == 16LL)) goto block135;
{
bool v20;
v20 = ((gea_arg_0->stereoMode) == (3));
if (!(v20)) goto block135;
if (!((gea_arg_0->editingChannel) != (1))) goto block138;
gea_arg_0->editingChannel = (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
block138:
return;
}
block135:
if (!(((b1)) == 17LL)) goto block141;
{
double b11;
b11 = (gea::remainder(((gea_arg_0->stereoMode) + (1)), (4)));
gea_arg_0->stereoMode = (b11);
if (!((b11) != (3))) goto block144;
gea_arg_0->editingChannel = (0);
block144:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_295(gea_arg_0->events, (113), ((b11) / (static_cast<long long>((4)) - (1))));
return;
}
block141:
if (!(((b1)) == 18LL)) goto block147;
{
double b12;
b12 = (gea::remainder(((gea_arg_0->shapeId) + (1)), (4)));
gea_arg_0->shapeId = (b12);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_295(gea_arg_0->events, (109), ((b12) / (static_cast<long long>((4)) - (1))));
return;
}
block147:
if (!(((b1)) >= 300LL)) goto block153;
{
bool v21;
v21 = ((b1) < (static_cast<long long>((300)) + (16)));
if (!(v21)) goto block153;
{
long long v189;
long long b13;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v189 = gea_body_fn_decl_f2_1712(gea_arg_0);
b13 = (v189 + ((b1) - (300)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_1023_stable_borrow(gea_this, gea_arg_0, (b13));
return;
}
}
block153:
if (!(((b1)) >= 400LL)) goto block159;
{
bool v22;
v22 = ((b1) < (static_cast<long long>((400)) + (16)));
if (!(v22)) goto block159;
{
long long v199;
long long b14;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v199 = gea_body_fn_decl_f2_1712(gea_arg_0);
b14 = (v199 + ((b1) - (400)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_1130_stable_borrow(gea_this, gea_arg_0, (b14));
return;
}
}
block159:
if (!(((b1)) >= 200LL)) goto block165;
{
bool v23;
v23 = ((b1) < (static_cast<long long>((200)) + (16)));
if (!(v23)) goto block165;
{
long long v209;
long long b15;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v209 = gea_body_fn_decl_f2_1712(gea_arg_0);
b15 = (v209 + ((b1) - (200)));
if (!((b15) < gea::integerBoundLess((gea_arg_0->activeLength)))) goto block165;
if (!(((gea::bitwiseAnd((b0), (8)))) != 0LL)) goto block170;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_1270_stable_borrow(gea_this, gea_arg_0, (b15));
goto block165;
block170:
if (!(((gea::bitwiseAnd((b0), (1)))) != 0LL)) goto block173;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_1023_stable_borrow(gea_this, gea_arg_0, (b15));
goto block165;
block173:
if (!(((gea::bitwiseAnd((b0), (2)))) != 0LL)) goto block176;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_1130_stable_borrow(gea_this, gea_arg_0, (b15));
goto block165;
block176:
{
double b16;
double b17;
long long b18;
double b19;
b16 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b17 = (gea_body_fn_decl_f2_1729(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b18 = (gea_body_fn_decl_f2_981(gea_arg_0, (b16), (b17)));
b19 = (gea_body_fn_decl_f1_628((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b18), (gea_arg_0->activeLength), (b15), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_851_stable_borrow(gea_this, gea_arg_0, (b19));
}
}
}
block165:
return;
}
block79:
{
long long v14;
if (!(((b1)) == 12LL)) goto block83;
v14 = (1);
goto block84;
block83:
v14 = (-(1));
block84:
{
long long b20;
double b21;
b20 = v14;
b21 = (gea_body_fn_decl_f4_40(((gea_arg_0->activeLength) + (b20)), (1), (32)));
if (!((b21) != (gea_arg_0->activeLength))) goto block87;
gea_arg_0->activeLength = (b21);
if (!((b21) <= (16))) goto block93;
{
bool v15;
v15 = ((gea_arg_0->gridPage) != (0));
if (!(v15)) goto block93;
gea_arg_0->gridPage = (0);
}
block93:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_295(gea_arg_0->events, (104), (((b21) - (1)) / (static_cast<long long>((32)) - (1))));
block87:
return;
}
}
}
block19:
{
long long v4;
if (!(((b1)) == 4LL)) goto block23;
v4 = (1);
goto block24;
block23:
v4 = (0);
block24:
{
long long b22;
b22 = v4;
gea_arg_0->selectedBank = (b22);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_409(gea_arg_0->events, (b22));
return;
}
}
}
block10:
{
long long v2;
if (!(((b1)) == 2LL)) goto block14;
v2 = (1);
goto block15;
block14:
v2 = (-(1));
block15:
{
long long b23;
double b24;
double b25;
b23 = v2;
b24 = (gea::remainder((((gea_arg_0->presetIndex) + (b23)) + (16)), (16)));
gea_arg_0->presetIndex = (b24);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_arg_0);
b25 = ((b24) / (static_cast<long long>((16)) - (1)));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_436(gea_arg_0->events, (b24), (b25));
return;
}
}
}
}
void gea_body_fn_decl_f8_1412(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
return gea_body_fn_decl_f8_1412_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
void gea_body_fn_decl_f8_2744_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
double v0;
if (!((gea_arg_3).has_value())) goto block2;
v0 = ((*gea_arg_3));
goto block3;
block2:
v0 = (0);
block3:
{
double b0;
double v7;
b0 = v0;
v7 = gea_arg_0->activeDragKnob;
if (!(v7 >= (0))) goto block6;
{
long long v1;
bool b1;
b1 = (((gea::bitwiseAnd((b0), (1)))) != 0LL);
if (!(b1)) goto block8;
v1 = (1);
goto block9;
block8:
v1 = (0);
block9:
{
long long v2;
double b2;
gea_arg_0->dragFineActive = v1;
b2 = ((gea_arg_0->dragLastY) - (gea_arg_2));
gea_arg_0->dragLastY = (gea_arg_2);
if (!(v7 == (100))) goto block11;
v2 = (220);
goto block12;
block11:
v2 = (160);
block12:
{
long long v3;
long long b3;
b3 = v2;
if (!(b1)) goto block14;
v3 = ((b3) * (4));
goto block15;
block14:
v3 = (b3);
block15:
{
long long b4;
double b5;
double v29;
b4 = v3;
b5 = (gea_body_fn_decl_f4_16(((gea_arg_0->dragCurrentValue) + ((b2) / (b4)))));
gea_arg_0->dragCurrentValue = (b5);
v29 = gea_arg_0->activeDragKnob;
if (!(v29 == (100))) goto block17;
{
double v35;
double b6;
double v40;
v35 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product(((30) + (gea::float64Product((b5) * (270)))) * (10)))));
b6 = (v35 / (10));
v40 = std::fabs(static_cast<double>(((gea_arg_0->internalBpm) - (b6))));
if (!(v40 > (0.0001))) goto block24;
gea_arg_0->internalBpm = (b6);
if (!((gea_arg_0->hostSyncActive) == (0))) goto block23;
gea_arg_0->effectiveBpm = (b6);
block23:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_254(gea_arg_0->events, (102), (((b6) - (30)) / (270)));
goto block24;
}
block17:
{
double b7;
double b8;
double v54;
b7 = v29;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b8 = (gea_body_fn_decl_f2_2488(gea_arg_0, (b7)));
v54 = std::fabs(static_cast<double>(((b8) - (b5))));
if (!(v54 > (0.00001))) goto block26;
{
long long v59;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_2534(gea_arg_0, (b7), (b5));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
v59 = gea_body_fn_decl_f8_320((b7));
gea_body_fn_decl_f6_254(gea_arg_0->events, v59, (b5));
goto block24;
}
block26:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1522(gea_arg_0);
}
block24:
return;
}
}
}
}
block6:
{
long long b9;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b9 = (gea_body_fn_decl_f8_368_stable_borrow(gea_this, (gea_arg_1), (gea_arg_2), gea_arg_0));
if (!((b9) != (gea_arg_0->hoverTarget))) goto block30;
gea_arg_0->hoverTarget = (b9);
if (!(((b9)) >= 100LL)) goto block35;
{
bool v4;
v4 = ((b9) < (static_cast<long long>((100)) + (4)));
if (!(v4)) goto block35;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1522(gea_arg_0);
goto block30;
}
block35:
if (!(((b9)) >= 200LL)) goto block38;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1552(gea_arg_0);
goto block30;
block38:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_arg_0);
block30:
return;
}
}
}
void gea_body_fn_decl_f8_2744(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
return gea_body_fn_decl_f8_2744_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
void gea_body_fn_decl_f8_3072_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& , const gea::Ref<gea_class_decl_f2_654>& gea_arg_0) {
double v0;
v0 = gea_arg_0->activeDragKnob;
if (!(v0 >= (0))) goto block3;
{
double b0;
b0 = v0;
gea_arg_0->activeDragKnob = (-(1));
gea_arg_0->dragFineActive = (0);
if (!((b0) == (100))) goto block5;
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_276(gea_arg_0->events, (102));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_arg_0);
goto block3;
block5:
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_276(gea_arg_0->events, (gea_body_fn_decl_f8_320((b0))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1522(gea_arg_0);
}
block3:
if (!((gea_arg_0->pressedTarget) != (0))) goto block9;
gea_arg_0->pressedTarget = (0);
block9:
return;
}
void gea_body_fn_decl_f8_3072(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0) {
return gea_body_fn_decl_f8_3072_stable_borrow(gea_this, gea_arg_0);
}
void gea_body_fn_decl_f8_3161_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_3072_stable_borrow(gea_this, gea_arg_0);
if (!((gea_arg_0->hoverTarget) != (0))) goto block3;
gea_arg_0->hoverTarget = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1431(gea_arg_0);
block3:
return;
}
void gea_body_fn_decl_f8_3161(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0) {
return gea_body_fn_decl_f8_3161_stable_borrow(gea_this, gea_arg_0);
}
void gea_body_fn_decl_f8_3196_stable_borrow(const gea::Ref<gea_class_decl_f8_357>& gea_this, const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
long long v0;
long long b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f8_368_stable_borrow(gea_this, (gea_arg_1), (gea_arg_2), gea_arg_0));
if (!((gea_arg_3) < (0))) goto block2;
v0 = (1);
goto block3;
block2:
{
long long v1;
if (!((gea_arg_3) > (0))) goto block5;
v1 = (-(1));
goto block6;
block5:
v1 = (0);
block6:
v0 = v1;
}
block3:
{
long long b1;
b1 = v0;
if (!(((b1)) == 0LL)) goto block9;
return;
block9:
if (!(((b0)) >= 100LL)) goto block15;
{
bool v2;
v2 = ((b0) < (static_cast<long long>((100)) + (4)));
if (!(v2)) goto block15;
{
long long b2;
long long b3;
double b4;
double b5;
double v32;
b2 = ((b0) - (100));
b3 = (gea_body_fn_decl_f8_320((b2)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f2_2488(gea_arg_0, (b2)));
b5 = (gea_body_fn_decl_f4_16(((b4) + (gea::float64Product((b1) * (0.05))))));
v32 = std::fabs(static_cast<double>(((b5) - (b4))));
if (!(v32 > (0.000001))) goto block18;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_2534(gea_arg_0, (b2), (b5));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_235(gea_arg_0->events, (b3));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_254(gea_arg_0->events, (b3), (b5));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_276(gea_arg_0->events, (b3));
block18:
return;
}
}
block15:
if (!(((b0)) == 9LL)) goto block21;
{
double v45;
double b6;
double v50;
v45 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>(((gea_arg_0->internalBpm) + (b1))));
b6 = (gea_body_fn_decl_f4_40(v45, (30), (300)));
v50 = std::fabs(static_cast<double>(((b6) - (gea_arg_0->internalBpm))));
if (!(v50 > (0.0001))) goto block21;
gea_arg_0->internalBpm = (b6);
if (!((gea_arg_0->hostSyncActive) == (0))) goto block27;
gea_arg_0->effectiveBpm = (b6);
block27:
{
double b7;
b7 = (((b6) - (30)) / (270));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1492(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_235(gea_arg_0->events, (102));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_254(gea_arg_0->events, (102), (b7));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_276(gea_arg_0->events, (102));
}
}
block21:
return;
}
}
void gea_body_fn_decl_f8_3196(const gea::Ref<gea_class_decl_f8_357>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
return gea_body_fn_decl_f8_3196_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_110(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_118(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_126(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_134(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_142(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_150(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_158(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_166(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f5_174(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<uint32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f5_182(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<uint32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_190(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_198(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f5_206(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((8192)))));
}
void gea_body_fn_decl_f5_418(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (1), (0), (0), (b1), (b2), (0), (0), (0), (b0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_449(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
long long b0;
long long b1;
long long b2;
long long b3;
long long b4;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
b3 = gea_arg_3;
b4 = gea_arg_4;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (2), (b0), (b1), (b2), (b3), (0), (0), (0), (b4), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_526(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_1;
b1 = gea_arg_3;
b2 = gea_arg_5;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (4), (gea_arg_0), (b0), (gea_arg_2), (b1), (gea_arg_4), (0), (0), (b2), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_566(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) {
long long b0;
long long b1;
b0 = gea_arg_1;
b1 = gea_arg_3;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (5), (gea_arg_0), (b0), (gea_arg_2), (b1), (gea_arg_4), (gea_arg_5), (0), (gea_arg_6), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_609(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_3;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (6), (b0), (b1), (gea_arg_2), (gea_arg_2), (gea_arg_2), (0), (0), (b2), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_643(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (7), (b0), (b1), (b2), (b2), (b2), (gea_arg_3), (0), (gea_arg_4), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_680(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (8), (b0), (b1), (b2), (gea_arg_5), (gea_arg_3), (gea_arg_4), (0), (gea_arg_6), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_723(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (9), (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (0), (0), (gea_arg_5), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_763(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7) {
double v0;
long long b0;
long long b1;
long long b2;
long long b3;
long long b4;
long long b5;
long long b6;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
b3 = gea_arg_3;
b4 = gea_arg_5;
b5 = gea_arg_6;
b6 = gea_arg_7;
if (!((gea_arg_4) < (0))) goto block2;
v0 = (0);
goto block3;
block2:
{
double v1;
if (!((gea_arg_4) > (1))) goto block5;
v1 = (1);
goto block6;
block5:
v1 = (gea_arg_4);
block6:
v0 = v1;
}
block3:
{
double b7;
b7 = v0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (11), (b0), (b1), (b2), (b3), (b7), (b4), (0), (b5), (b6), (0), (0));
return;
}
}
void gea_body_fn_decl_f5_830_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_this, const std::string& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6) {
double v0;
if (!((gea_arg_5).has_value())) goto block2;
v0 = ((*gea_arg_5));
goto block3;
block2:
v0 = (0);
block3:
{
double v1;
double b3;
b3 = v0;
if (!((gea_arg_6).has_value())) goto block5;
v1 = ((*gea_arg_6));
goto block6;
block5:
v1 = (0);
block6:
{
double b4;
double b5;
long long b1;
long long b6;
long long b0;
long long v9;
gea::runtime::string::Utf16Metadata gea_string_metadata_0;
std::size_t gea_string_metadata_0_units;
bool gea_string_metadata_0_basic_latin;
b4 = v1;
b5 = (gea_this->textArenaUsed);
b1 = (0);
b6 = (static_cast<double>(gea::runtime::string::utf16Length(gea_arg_0)));
b0 = (0);
v9 = b6;
gea_string_metadata_0 = gea::runtime::string::utf16Metadata(gea_arg_0);
gea_string_metadata_0_units = gea_string_metadata_0.units;
gea_string_metadata_0_basic_latin = gea_string_metadata_0.basicLatin;
block7:
if (!((b0) < v9)) goto block11;
if ((gea_this->textArenaUsed) >= (8192)) goto block11;
{
double b2;
b2 = (gea::runtime::string::charCodeAtWithMetadata(gea_arg_0, (b0), gea_string_metadata_0_units, gea_string_metadata_0_basic_latin, gea_string_metadata_0.cursor));
if ((b2) < (32)) goto block18;
{
bool v2;
v2 = ((b2) > (126));
if (!(v2)) goto block20;
}
block18:
b2 = (63);
block20:
gea_this->textArena->setElement((gea_this->textArenaUsed), (b2));
gea_this->textArenaUsed = ((gea_this->textArenaUsed) + (1));
b1 = ((b1) + (1));
b0 = ((b0) + 1);
goto block7;
}
block11:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_238(gea_this, (10), (gea_arg_1), (gea_arg_2), (gea_arg_3), (0), (b3), (b4), (0), (gea_arg_4), (0), (b5), (b1));
return;
}
}
}
void gea_body_fn_decl_f5_830(const gea::Ref<gea_class_decl_f5_97>& gea_this, std::string gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6) {
return gea_body_fn_decl_f5_830_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), std::move(gea_arg_6));
}
void gea_body_fn_decl_f7_31_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7) {
long long b0;
long long b1;
long long b2;
long long b3;
long long b4;
long long b5;
long long b6;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_3;
b3 = gea_arg_4;
b4 = gea_arg_5;
b5 = gea_arg_6;
b6 = gea_arg_7;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_0, (b0), (b1), (b2), (b3), (b4), (b5));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_566(gea_arg_0, (b0), (b1), (b2), (b3), (b4), (1), (b6));
return;
}
void gea_body_fn_decl_f7_31(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7) {
return gea_body_fn_decl_f7_31_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), std::move(gea_arg_6), std::move(gea_arg_7));
}
void gea_body_fn_decl_f7_84_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11) {
double v0;
long long b0;
long long b1;
long long b2;
long long b3;
long long b4;
long long b5;
long long b6;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_3;
b3 = gea_arg_4;
b4 = gea_arg_6;
b5 = gea_arg_7;
b6 = gea_arg_8;
if (!((gea_arg_9).has_value())) goto block2;
v0 = ((*gea_arg_9));
goto block3;
block2:
v0 = (11);
block3:
{
double v1;
double b7;
b7 = v0;
if (!((gea_arg_10).has_value())) goto block5;
v1 = ((*gea_arg_10));
goto block6;
block5:
v1 = (5);
block6:
{
double v2;
double b8;
b8 = v1;
if (!((gea_arg_11).has_value())) goto block8;
v2 = ((*gea_arg_11));
goto block9;
block8:
v2 = (1);
block9:
{
double b9;
b9 = v2;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_0, (b0), (b1), (b2), (b3), (b8), (b4));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_566(gea_arg_0, (b0), (b1), (b2), (b3), (b8), (1), (b5));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_0, gea_arg_5, ((b0) + (gea::float64Product((b2) * (0.5)))), (((b1) + (gea::float64Product((b3) * (0.5)))) + (gea::float64Product((b7) * (0.34)))), (b7), (b6), (gea::Optional<double>{(1)}), (gea::Optional<double>{(b9)}));
return;
}
}
}
}
void gea_body_fn_decl_f7_84(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11) {
return gea_body_fn_decl_f7_84_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, std::move(gea_arg_6), std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10), std::move(gea_arg_11));
}
void gea_body_fn_decl_f7_182_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, const std::string& gea_arg_5, const std::string& gea_arg_6, double gea_arg_7, long long gea_arg_8, long long gea_arg_9, long long gea_arg_10, long long gea_arg_11, long long gea_arg_12, bool gea_arg_13) {
double v0;
long long b0;
long long b1;
long long b2;
long long b3;
long long b4;
long long b5;
long long b6;
long long b7;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_3;
b3 = gea_arg_8;
b4 = gea_arg_9;
b5 = gea_arg_10;
b6 = gea_arg_11;
b7 = gea_arg_12;
if (!((gea_arg_4) < (0))) goto block2;
v0 = (0);
goto block3;
block2:
{
double v1;
if (!((gea_arg_4) > (1))) goto block5;
v1 = (1);
goto block6;
block5:
v1 = (gea_arg_4);
block6:
v0 = v1;
}
block3:
{
double b8;
double b9;
double b10;
double b11;
long long b12;
b8 = v0;
b9 = (gea_global_decl_f7_12);
b10 = ((gea_global_decl_f7_12) + (gea_global_decl_f7_23));
b11 = ((gea_global_decl_f7_12) + (gea::float64Product((b8) * (gea_global_decl_f7_23))));
b12 = ((b2) + (6));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_680(gea_arg_0, (b0), (b1), (b12), (b9), (b10), (3.5), (b3));
if (!((b8) > (0.004))) goto block9;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_680(gea_arg_0, (b0), (b1), (b12), (b9), (b11), (3.8), (gea_arg_7));
block9:
{
double v2;
long long v38;
long long v39;
long long v40;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_609(gea_arg_0, (b0), (b1), (b2), (b4));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v38 = b0;
v39 = b1;
v40 = b2;
if (!(gea_arg_13)) goto block11;
v2 = (1.8);
goto block12;
block11:
v2 = (1.1);
block12:
{
double v3;
if (!(gea_arg_13)) goto block14;
v3 = (gea_arg_7);
goto block15;
block14:
v3 = (b5);
block15:
{
double b13;
double b14;
double b15;
double b16;
gea_body_fn_decl_f5_643(gea_arg_0, v38, v39, v40, v2, v3);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_643(gea_arg_0, (b0), (b1), ((b2) - (4)), (1), (b3));
b13 = (gea::float64Product((b2) * (0.28)));
b14 = ((b2) - (3.5));
b15 = (gea::host::Math::detail::cos_invoke(nullptr, static_cast<double>((b11))));
b16 = (gea::host::Math::detail::sin_invoke(nullptr, static_cast<double>((b11))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_723(gea_arg_0, ((b0) + (gea::float64Product((b15) * (b13)))), ((b1) + (gea::float64Product((b16) * (b13)))), ((b0) + (gea::float64Product((b15) * (b14)))), ((b1) + (gea::float64Product((b16) * (b14)))), (2.4), (gea_arg_7));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v85 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_0, gea_arg_5, (b0), (((b1) - (b2)) - (14)), (10), (b6), v85, v85);
}
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v93 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_0, gea_arg_6, (b0), (((b1) + (b2)) + (21)), (11), (b7), v93, v93);
}
return;
}
}
}
}
}
void gea_body_fn_decl_f7_182(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, double gea_arg_7, long long gea_arg_8, long long gea_arg_9, long long gea_arg_10, long long gea_arg_11, long long gea_arg_12, bool gea_arg_13) {
return gea_body_fn_decl_f7_182_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, gea_arg_6, std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10), std::move(gea_arg_11), std::move(gea_arg_12), std::move(gea_arg_13));
}
std::string gea_body_fn_decl_f0_339(double gea_arg_0) {
double b0;
double b1;
b0 = (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_arg_0) * (10))))));
b1 = (gea::host::Math::detail::floor_invoke(nullptr, static_cast<double>(((b0) / (10)))));
return (gea::concatStrings({gea::host::detail::NumberText(static_cast<double>((b1))), ("."), gea::host::detail::NumberText(static_cast<double>(((b0) - (gea::float64Product((b1) * (10))))))}));
}
void gea_body_fn_decl_f0_393_stable_borrow(const gea::Ref<gea_class_decl_f0_390>& , const gea::Ref<gea_class_decl_f2_654>& gea_arg_0, const gea::Ref<gea_class_decl_f5_97>& gea_arg_1) {
bool v0;
std::string v97;
bool b25;
bool v109;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_219(gea_arg_1);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_418(gea_arg_1, (269687295), (900), (420));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_449(gea_arg_1, (0), (0), (900), (54), (202315007));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_723(gea_arg_1, (0), (54), (900), (54), (1), (573126399));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (20), (14), (6), (26), (3), (4120775679));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, ("MORSE"), (34), (30), (17), (4025744127), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v91 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, ("RHYTHMIC TREMOLO"), (34), (44), (9), (1685095679), v91, v91);
}
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (216), (12), (26), (30), ("<"), (505754367), (707936511), (4025744127), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (246), (12), (184), (30), (4), (320282623));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_566(gea_arg_1, (246), (12), (184), (30), (4), (1), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v97 = gea_body_fn_decl_f2_495((gea_arg_0->presetIndex));
{ auto&& v101 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, std::move(v97), ((246) + (gea::float64Product((184) * (0.5)))), (static_cast<long long>((12)) + (19)), (10), (4025744127), v101, v101);
}
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (434), (12), (26), (30), (">"), (505754367), (707936511), (4025744127), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
b25 = ((gea_arg_0->selectedBank) == (0));
v109 = (gea_arg_0->pendingBank) == (0);
if (!(v109)) goto block2;
v0 = ((gea_arg_0->playingBank) != (0));
goto block3;
block2:
v0 = v109;
block3:
{
long long v1;
bool b26;
b26 = v0;
if (!(b25)) goto block5;
v1 = (1547438847);
goto block6;
block5:
v1 = (505754367);
block6:
{
long long v2;
if (!(b25)) goto block8;
v2 = (4120775679);
goto block9;
block8:
{
long long v3;
if (!(b26)) goto block11;
v3 = (886282751);
goto block12;
block11:
v3 = (707936511);
block12:
v2 = v3;
}
block9:
{
long long v4;
if (!(b25)) goto block14;
v4 = (4120775679);
goto block15;
block14:
v4 = (2594617599);
block15:
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (492), (12), (54), (30), ("BANK A"), v1, v2, v4, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!((gea_arg_0->playingBank) == (0))) goto block17;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_609(gea_arg_1, (static_cast<long long>((492)) + (8)), (static_cast<long long>((12)) + (7)), (2.8), (886282751));
goto block18;
block17:
if (!(b26)) goto block18;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_643(gea_arg_1, (static_cast<long long>((492)) + (8)), (static_cast<long long>((12)) + (7)), (3), (1.5), (4120775679));
block18:
{
bool v5;
bool b27;
bool v129;
b27 = ((gea_arg_0->selectedBank) == (1));
v129 = (gea_arg_0->pendingBank) == (1);
if (!(v129)) goto block23;
v5 = ((gea_arg_0->playingBank) != (1));
goto block24;
block23:
v5 = v129;
block24:
{
long long v6;
bool b28;
b28 = v5;
if (!(b27)) goto block26;
v6 = (239555839);
goto block27;
block26:
v6 = (505754367);
block27:
{
long long v7;
if (!(b27)) goto block29;
v7 = (584314623);
goto block30;
block29:
{
long long v8;
if (!(b28)) goto block32;
v8 = (886282751);
goto block33;
block32:
v8 = (707936511);
block33:
v7 = v8;
}
block30:
{
long long v9;
if (!(b27)) goto block35;
v9 = (584314623);
goto block36;
block35:
v9 = (2594617599);
block36:
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (550), (12), (54), (30), ("BANK B"), v6, v7, v9, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!((gea_arg_0->playingBank) == (1))) goto block38;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_609(gea_arg_1, (static_cast<long long>((550)) + (8)), (static_cast<long long>((12)) + (7)), (2.8), (886282751));
goto block39;
block38:
if (!(b28)) goto block39;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_643(gea_arg_1, (static_cast<long long>((550)) + (8)), (static_cast<long long>((12)) + (7)), (3), (1.5), (584314623));
block39:
{
long long v10;
double v146;
bool b29;
std::string v148;
std::string v149;
v146 = gea_arg_0->chainMode;
b29 = (v146 >= (2));
v148 = gea_body_fn_decl_f2_367(v146);
gea::concatStringsInto(v149, ("CHAIN "), v148);
if (!(b29)) goto block44;
v10 = (2810968831);
goto block45;
block44:
v10 = (707936511);
block45:
{
long long v11;
if (!(b29)) goto block47;
v11 = (2810968831);
goto block48;
block47:
v11 = (2594617599);
block48:
{
std::string v12;
bool b30;
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (616), (12), (86), (30), std::move(v149), (505754367), v10, v11, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
b30 = ((gea_arg_0->quantize) != (0));
if (!(b30)) goto block50;
gea::detail::assignString(v12, ("Q ON"));
goto block51;
block50:
gea::detail::assignString(v12, ("Q OFF"));
block51:
{
long long v13;
if (!(b30)) goto block53;
v13 = (886282751);
goto block54;
block53:
v13 = (707936511);
block54:
{
long long v14;
if (!(b30)) goto block56;
v14 = (886282751);
goto block57;
block56:
v14 = (1685095679);
block57:
{
std::string v15;
bool b31;
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (710), (12), (54), (30), std::move(v12), (505754367), v13, v14, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
b31 = ((gea_arg_0->bypass) != (0));
if (!(b31)) goto block59;
gea::detail::assignString(v15, ("BYPASSED"));
goto block60;
block59:
gea::detail::assignString(v15, ("ACTIVE"));
block60:
{
long long v16;
if (!(b31)) goto block62;
v16 = (991239935);
goto block63;
block62:
v16 = (321594623);
block63:
{
long long v17;
if (!(b31)) goto block65;
v17 = (4097793791);
goto block66;
block65:
v17 = (886282751);
block66:
{
long long v18;
if (!(b31)) goto block68;
v18 = (4097793791);
goto block69;
block68:
v18 = (886282751);
block69:
{
std::string v19;
bool b32;
bool b33;
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (776), (12), (104), (30), std::move(v15), v16, v17, v18, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f7_31_stable_borrow(gea_arg_1, (20), (66), (248), (140), (8), (387720447), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, ("CLOCK & TIMING"), (static_cast<long long>((20)) + (14)), (static_cast<long long>((66)) + (21)), (10), (2594617599), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
b32 = ((gea_arg_0->syncEnabled) != (0));
b33 = ((gea_arg_0->hostSyncActive) != (0));
if (!(b33)) goto block71;
gea::detail::assignString(v19, ("DAW LOCK"));
goto block72;
block71:
{
std::string v20;
if (!(b32)) goto block74;
gea::detail::assignString(v20, ("SYNC ON"));
goto block75;
block74:
gea::detail::assignString(v20, ("INT CLK"));
block75:
gea::detail::assignString(v19, std::move(v20));
}
block72:
{
long long v21;
if (!(b33)) goto block77;
v21 = (239555839);
goto block78;
block77:
{
long long v22;
if (!(b32)) goto block80;
v22 = (1547438847);
goto block81;
block80:
v22 = (505754367);
block81:
v21 = v22;
}
block78:
{
long long v23;
if (!(b33)) goto block83;
v23 = (584314623);
goto block84;
block83:
{
long long v24;
if (!(b32)) goto block86;
v24 = (4120775679);
goto block87;
block86:
v24 = (707936511);
block87:
v23 = v24;
}
block84:
{
long long v25;
if (!(b33)) goto block89;
v25 = (584314623);
goto block90;
block89:
{
long long v26;
if (!(b32)) goto block92;
v26 = (4120775679);
goto block93;
block92:
v26 = (2594617599);
block93:
v25 = v26;
}
block90:
{
long long v27;
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (176), (76), (80), (24), std::move(v19), v21, v23, v25, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (34), (106), (112), (40), (5), (320282623));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b33)) goto block95;
v27 = (584314623);
goto block96;
block95:
v27 = (707936511);
block96:
{
long long v28;
double v192;
std::string v193;
double v195;
long long v196;
gea_body_fn_decl_f5_566(gea_arg_1, (34), (106), (112), (40), (5), (1), v27);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v192 = gea_body_fn_decl_f2_922(gea_arg_0);
v193 = gea_body_fn_decl_f0_339(v192);
v195 = (34) + (gea::float64Product((112) * (0.5)));
v196 = static_cast<long long>((106)) + (24);
if (!(b33)) goto block98;
v28 = (584314623);
goto block99;
block98:
v28 = (4120775679);
block99:
{
std::string v29;
{ auto&& v198 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, std::move(v193), v195, v196, (16), v28, v198, v198);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b33)) goto block101;
gea::detail::assignString(v29, ("HOST BPM"));
goto block102;
block101:
gea::detail::assignString(v29, ("INT BPM"));
block102:
{
std::string v30;
std::string v207;
double v239;
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, std::move(v29), ((34) + (gea::float64Product((112) * (0.5)))), (static_cast<long long>((106)) + (35)), (8), (1685095679), (gea::Optional<double>{(1)}), (gea::Optional<double>{(0)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (154), (106), (102), (40), (5), (320282623));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_566(gea_arg_1, (154), (106), (102), (40), (5), (1), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v207 = gea_body_fn_decl_f2_259((gea_arg_0->divisionIndex));
{ auto&& v211 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, std::move(v207), ((154) + (gea::float64Product((102) * (0.5)))), (static_cast<long long>((106)) + (24)), (15), (4025744127), v211, v211);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, ("DIVISION"), ((154) + (gea::float64Product((102) * (0.5)))), (static_cast<long long>((106)) + (35)), (8), (1685095679), (gea::Optional<double>{(1)}), (gea::Optional<double>{(0)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, ("PATTERN LENGTH"), (static_cast<long long>((20)) + (14)), (static_cast<long long>((160)) + (18)), (9), (2594617599), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (154), (160), (28), (28), ("-"), (505754367), (707936511), (4025744127), (gea::Optional<double>{(13)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (186), (160), (36), (28), (4), (320282623));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_566(gea_arg_1, (186), (160), (36), (28), (4), (1), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v230 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, static_cast<std::string>((std::string(gea::host::detail::toString(static_cast<double>((gea_arg_0->activeLength)))))), ((186) + (gea::float64Product((36) * (0.5)))), (static_cast<long long>((160)) + (18)), (12), (4025744127), v230, v230);
}
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (226), (160), (28), (28), ("+"), (505754367), (707936511), (4025744127), (gea::Optional<double>{(13)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f7_31_stable_borrow(gea_arg_1, (282), (66), (598), (140), (8), (387720447), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, ("MODULATION & ENVELOPE"), (static_cast<long long>((282)) + (16)), (static_cast<long long>((66)) + (21)), (10), (2594617599), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v239 = gea_arg_0->isPlaying;
if (!(v239 != (0))) goto block104;
gea::detail::assignString(v30, ("TRANSPORT RUN"));
goto block105;
block104:
gea::detail::assignString(v30, ("STANDBY"));
block105:
{
long long v31;
long long v242;
long long v243;
v242 = (static_cast<long long>((282)) + (598)) - (16);
v243 = static_cast<long long>((66)) + (21);
if (!(v239 != (0))) goto block107;
v31 = (886282751);
goto block108;
block107:
v31 = (1685095679);
block108:
{
gea::Ref<gea::ArrayObject<std::string>> v247;
gea::Ref<gea::ArrayObject<std::string>> b23;
gea::Ref<gea::ArrayObject<double>> v248;
gea::Ref<gea::ArrayObject<double>> b24;
double v249;
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, std::move(v30), v242, v243, (9), v31, (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
v247 = gea::makeRef<gea::ArrayObject<std::string>>();
v247->push(("DEPTH"));
v247->push(("GATE"));
v247->push(("MIX"));
v247->push(("SWING"));
b23 = std::move(v247);
v248 = gea::makeRef<gea::ArrayObject<double>>();
v248->push((4120775679));
v248->push((584314623));
v248->push((886282751));
v248->push((2810968831));
b24 = std::move(v248);
v249 = gea_arg_0->activeDragKnob;
if (!(v249 >= (0))) goto block114;
{
bool v32;
v32 = (v249 < (4));
if (!(v32)) goto block114;
{
std::string v33;
double b34;
double b35;
b34 = v249;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b35 = (gea_body_fn_decl_f2_2689(gea_arg_0, (b34)));
if (!((gea_arg_0->dragFineActive) != (0))) goto block116;
gea::detail::assignString(v33, (" FINE"));
goto block117;
block116:
gea::detail::assignString(v33, (""));
block117:
{
std::string b36;
long long b37;
double b38;
long long b39;
gea::detail::assignString(b36, std::move(v33));
b37 = (156);
b38 = (((282) + (gea::float64Product((598) * (0.5)))) - (gea::float64Product((b37) * (0.5))));
b39 = (static_cast<long long>((66)) + (7));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (b38), (b39), (b37), (18), (4), (320282623));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_566(gea_arg_1, (b38), (b39), (b37), (18), (4), (1), (b24->readElementAt((b34))));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v282 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, static_cast<std::string>((gea::concatStrings({(b23->readElementAt((b34))), (" "), gea::host::detail::NumberText(static_cast<double>((b35))), ("%"), b36}))), ((b38) + (gea::float64Product((b37) * (0.5)))), ((b39) + (13)), (9), (b24->readElementAt((b34))), v282, v282);
}
}
}
}
block114:
{
bool v34;
long long b0;
gea::ArrayObject<std::string>::Cell* gea_dense_0;
gea::ArrayObject<double>::Cell* gea_dense_1;
bool gea_dense_ok_0;
double b2;
double b3;
bool b1;
long long v298;
std::optional<std::string> gea_dense_read_132;
b0 = (0);
gea_dense_0 = b23->cells.data();
gea_dense_1 = b24->cells.data();
gea_dense_ok_0 = b23->hasOrdinaryDenseStorage() && b23->holes.empty() && gea::denseIndexWindow(b23->cells.size(), b0, 0, (4), 1, false, false) && b24->hasOrdinaryDenseStorage() && b24->holes.empty() && gea::denseIndexWindow(b24->cells.size(), b0, 0, (4), 1, false, false);
block118:
if (!(((b0)) < 4LL)) goto block122;
{
bool v292;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f2_2488(gea_arg_0, (b0)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f2_2689(gea_arg_0, (b0)));
v292 = (gea_arg_0->activeDragKnob) == (b0);
if (!(v292)) goto block124;
v34 = v292;
goto block125;
block124:
v34 = ((gea_arg_0->hoverTarget) == ((100) + (b0)));
block125:
b1 = v34;
v298 = gea_body_fn_decl_f9_882((b0));
gea_body_fn_decl_f7_182_stable_borrow(gea_arg_1, v298, (146), (28), (b2), static_cast<std::string>(((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_0[static_cast<std::size_t>((b0))].value : std::as_const(gea_dense_read_132.emplace(b23->readElementAtIndex((b0))))))), static_cast<std::string>((gea::concatStrings({gea::host::detail::NumberText(static_cast<double>((b3))), ("%")}))), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_1[static_cast<std::size_t>((b0))].value : b24->readElementAtIndex((b0)))), (674316543), (556283135), (960780287), (2594617599), (4025744127), (b1));
b0 = ((b0) + 1);
goto block118;
}
block122:
{
std::string v35;
gea_body_fn_decl_f7_31_stable_borrow(gea_arg_1, (20), (218), (860), (186), (8), (387720447), (707936511));
if (!((gea_arg_0->selectedBank) == (0))) goto block127;
gea::detail::assignString(v35, ("BANK A"));
goto block128;
block127:
gea::detail::assignString(v35, ("BANK B"));
block128:
{
std::string v36;
std::string b40;
gea::detail::assignString(b40, std::move(v35));
if (!((gea_arg_0->stereoMode) == (3))) goto block130;
{
std::string v37;
if (!((gea_arg_0->editingChannel) == (0))) goto block133;
gea::detail::assignString(v37, (" [L]"));
goto block134;
block133:
gea::detail::assignString(v37, (" [R]"));
block134:
gea::detail::assignString(v36, std::move(v37));
goto block131;
}
block130:
gea::detail::assignString(v36, (""));
block131:
{
long long v38;
std::string b41;
std::string v315;
long long v316;
long long v317;
gea::detail::assignString(b41, std::move(v36));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea::concatStringsInto(v315, ("STEP SEQUENCER - "), b40, b41);
v316 = static_cast<long long>((20)) + (14);
v317 = static_cast<long long>((218)) + (20);
if (!((gea_arg_0->selectedBank) == (0))) goto block136;
v38 = (4120775679);
goto block137;
block136:
v38 = (584314623);
block137:
{
bool v39;
double v322;
bool b42;
bool b43;
bool v326;
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, std::move(v315), v316, v317, (10), v38, (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
v322 = gea_arg_0->gridPage;
b42 = (v322 == (0));
b43 = ((gea_arg_0->activeLength) > (16));
v326 = v322 == (1);
if (!(v326)) goto block139;
v39 = (b43);
goto block140;
block139:
v39 = v326;
block140:
{
long long v40;
bool b44;
b44 = v39;
if (!(b42)) goto block142;
v40 = (1547438847);
goto block143;
block142:
v40 = (505754367);
block143:
{
long long v41;
if (!(b42)) goto block145;
v41 = (4120775679);
goto block146;
block145:
v41 = (707936511);
block146:
{
long long v42;
if (!(b42)) goto block148;
v42 = (4120775679);
goto block149;
block148:
v42 = (2594617599);
block149:
{
long long v43;
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (336), (224), (56), (20), ("1-16"), v40, v41, v42, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(b44)) goto block151;
v43 = (239555839);
goto block152;
block151:
v43 = (505754367);
block152:
{
long long v44;
if (!(b44)) goto block154;
v44 = (584314623);
goto block155;
block154:
{
long long v45;
if (!(b43)) goto block157;
v45 = (707936511);
goto block158;
block157:
v45 = (505688319);
block158:
v44 = v45;
}
block155:
{
long long v46;
if (!(b44)) goto block160;
v46 = (584314623);
goto block161;
block160:
{
long long v47;
if (!(b43)) goto block163;
v47 = (2594617599);
goto block164;
block163:
v47 = (1685095679);
block164:
v46 = v47;
}
block161:
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (396), (224), (56), (20), ("17-32"), v43, v44, v46, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!((gea_arg_0->stereoMode) == (3))) goto block167;
{
long long v48;
bool b45;
b45 = ((gea_arg_0->editingChannel) == (0));
if (!(b45)) goto block169;
v48 = (1547438847);
goto block170;
block169:
v48 = (505754367);
block170:
{
long long v49;
if (!(b45)) goto block172;
v49 = (4120775679);
goto block173;
block172:
v49 = (707936511);
block173:
{
long long v50;
if (!(b45)) goto block175;
v50 = (4120775679);
goto block176;
block175:
v50 = (2594617599);
block176:
{
long long v51;
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (462), (224), (30), (20), ("L"), v48, v49, v50, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(!(b45))) goto block178;
v51 = (239555839);
goto block179;
block178:
v51 = (505754367);
block179:
{
long long v52;
if (!(!(b45))) goto block181;
v52 = (584314623);
goto block182;
block181:
v52 = (707936511);
block182:
{
long long v53;
if (!(!(b45))) goto block184;
v53 = (584314623);
goto block185;
block184:
v53 = (2594617599);
block185:
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (496), (224), (30), (20), ("R"), v51, v52, v53, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
}
}
}
}
}
}
block167:
{
std::string v362;
std::string v368;
long long b46;
double b47;
bool b48;
long long b4;
long long v377;
double v378;
v362 = gea_body_fn_decl_f2_457((gea_arg_0->stereoMode));
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (540), (224), (128), (20), static_cast<std::string>((gea::concatStrings({("STEREO: "), v362}))), (505754367), (707936511), (2594617599), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
v368 = gea_body_fn_decl_f2_419((gea_arg_0->shapeId));
gea_body_fn_decl_f7_84_stable_borrow(gea_arg_1, (678), (224), (104), (20), std::move(v368), (505754367), (707936511), (2594617599), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b46 = (gea_body_fn_decl_f2_1712(gea_arg_0));
b47 = (gea_arg_0->activeLength);
b48 = ((gea_arg_0->playingBank) == (gea_arg_0->selectedBank));
b4 = (0);
v377 = b46;
v378 = b47;
block186:
if (!(((b4)) < 16LL)) goto block190;
{
bool v54;
long long b20;
double b21;
bool b22;
bool v387;
b20 = (v377 + (b4));
b21 = (gea_body_fn_decl_f9_913((b4)));
b22 = ((b20) < v378);
v387 = b22;
if (!(v387)) goto block192;
v54 = (b48);
goto block193;
block192:
v54 = v387;
block193:
{
bool v55;
if (!(v54)) goto block195;
v55 = ((gea_arg_0->playheadStep) == (b20));
goto block196;
block195:
v55 = v54;
block196:
{
bool b19;
b19 = v55;
if (!(b22)) goto block197;
goto block199;
block187:
b4 = ((b4) + 1);
goto block186;
block197:
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (b21), (256), (44.5), (98), (5), (303439615));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_566(gea_arg_1, (b21), (256), (44.5), (98), (5), (1), (505688319));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, static_cast<std::string>((std::string(gea::host::detail::toString(static_cast<double>(((b20) + (1))))))), ((b21) + (gea::float64Product((44.5) * (0.5)))), (static_cast<long long>((256)) + (15)), (9), (1685095679), (gea::Optional<double>{(1)}), (gea::Optional<double>{(0)}));
goto block187;
block199:
{
long long v56;
long long b15;
long long b16;
long long b17;
long long b18;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b15 = (gea_body_fn_decl_f2_2244(gea_arg_0, (b20)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b16 = (gea_body_fn_decl_f2_2296(gea_arg_0, (b20)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b17 = (gea_body_fn_decl_f2_2380(gea_arg_0, (b20)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b18 = (gea_body_fn_decl_f2_2317(gea_arg_0, (b20)));
if (!(((b15)) == 0LL)) goto block201;
v56 = (455159039);
goto block202;
block201:
v56 = (723785471);
block202:
{
long long v57;
long long b14;
b14 = v56;
if (!(b19)) goto block204;
v57 = (951974143);
goto block205;
block204:
{
long long v58;
if (!(((b15)) == 2LL)) goto block207;
v58 = (4120775679);
goto block208;
block207:
{
long long v59;
if (!(((b15)) == 1LL)) goto block210;
v59 = (3648456447);
goto block211;
block210:
v59 = (724845823);
block211:
v58 = v59;
}
block208:
v57 = v58;
}
block205:
{
double v60;
long long b13;
double v424;
b13 = v57;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (b21), (256), (44.5), (98), (5), (b14));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v424 = b21;
if (!(b19)) goto block213;
v60 = (2.5);
goto block214;
block213:
v60 = (1);
block214:
gea_body_fn_decl_f5_566(gea_arg_1, v424, (256), (44.5), (98), (5), v60, (b13));
if (!(b19)) goto block217;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, ((b21) + (3)), (static_cast<long long>((256)) + (2)), ((44.5) - (6)), (4), (2), (951974143));
block217:
{
double v61;
bool b12;
std::string v437;
b12 = (((gea::integerRemainder((b20), (4)))) == 0LL);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v437 = std::string(gea::host::detail::toString(static_cast<double>(((b20) + (1)))));
if (!(((b18)) > 1LL)) goto block219;
v61 = ((b21) + (12));
goto block220;
block219:
v61 = ((b21) + (gea::float64Product((44.5) * (0.5))));
block220:
{
long long v62;
long long v445;
v445 = static_cast<long long>((256)) + (16);
if (!(b19)) goto block222;
v62 = (951974143);
goto block223;
block222:
{
long long v63;
if (!(b12)) goto block225;
v63 = (4025744127);
goto block226;
block225:
v63 = (1685095679);
block226:
v62 = v63;
}
block223:
{
long long v65;
if (b12) goto block230;
{
bool v64;
v64 = (b19);
if (v64) goto block230;
v65 = (0);
goto block232;
}
block230:
v65 = (1);
block232:
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, std::move(v437), v61, v445, (9), v62, (gea::Optional<double>{(1)}), (gea::Optional<double>{v65}));
if (!(((b18)) > 1LL)) goto block238;
{
bool v66;
v66 = (((b15)) > 0LL);
if (!(v66)) goto block238;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (((b21) + (44.5)) - (19)), (static_cast<long long>((256)) + (6)), (16), (12), (2), (773801983));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v466 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, static_cast<std::string>((gea::concatStrings({("x"), gea::host::detail::NumberText(static_cast<long long>((b18)))}))), (((b21) + (44.5)) - (11)), (static_cast<long long>((256)) + (15)), (8), (2810968831), v466, v466);
}
}
block238:
if (!(((b15)) > 0LL)) goto block240;
{
long long v67;
if (!(((b15)) == 2LL)) goto block242;
v67 = (44);
goto block243;
block242:
v67 = (29);
block243:
{
long long v68;
long long b10;
long long b11;
b10 = v67;
b11 = ((static_cast<long long>((256)) + (69)) - (b10));
if (!(((b15)) == 2LL)) goto block245;
v68 = (4120775679);
goto block246;
block245:
v68 = (3648456447);
block246:
{
long long b9;
b9 = v68;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, ((b21) + (6)), (b11), ((44.5) - (12)), (b10), (3), (b9));
goto block247;
}
}
}
block240:
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, ((b21) + (10)), (static_cast<long long>((256)) + (46)), ((44.5) - (20)), (4), (2), (724845823));
block247:
{
long long v69;
double v488;
long long v490;
double v491;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v488 = (b21) + (4);
v490 = (static_cast<long long>((256)) + (98)) - (20);
v491 = (44.5) - (8);
if (!(((b17)) != 0LL)) goto block249;
v69 = (991239935);
goto block250;
block249:
v69 = (320282623);
block250:
{
std::string v70;
gea_body_fn_decl_f5_526(gea_arg_1, v488, v490, v491, (15), (3), v69);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(((b17)) != 0LL)) goto block252;
gea::detail::assignString(v70, ("STAC"));
goto block253;
block252:
{
std::string v71;
if (!(((b15)) == 2LL)) goto block255;
gea::detail::assignString(v71, ("ACC"));
goto block256;
block255:
{
std::string v72;
if (!(((b15)) == 1LL)) goto block258;
gea::detail::assignString(v72, ("ON"));
goto block259;
block258:
gea::detail::assignString(v72, ("---"));
block259:
gea::detail::assignString(v71, std::move(v72));
}
block256:
gea::detail::assignString(v70, std::move(v71));
}
block253:
{
long long v73;
double v502;
long long v504;
v502 = (b21) + (gea::float64Product((44.5) * (0.5)));
v504 = (static_cast<long long>((256)) + (98)) - (9);
if (!(((b17)) != 0LL)) goto block261;
v73 = (4097793791);
goto block262;
block261:
{
long long v74;
if (!(((b15)) == 2LL)) goto block264;
v74 = (4120775679);
goto block265;
block264:
{
long long v75;
if (!(((b15)) == 1LL)) goto block267;
v75 = (2594617599);
goto block268;
block267:
v75 = (1685095679);
block268:
v74 = v75;
}
block265:
v73 = v74;
}
block262:
{
long long v77;
if (((b17)) != 0LL) goto block272;
{
bool v76;
v76 = (((b15)) == 2LL);
if (v76) goto block272;
v77 = (0);
goto block274;
}
block272:
v77 = (1);
block274:
{
bool v78;
bool v519;
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, std::move(v70), v502, v504, (8), v73, (gea::Optional<double>{(1)}), (gea::Optional<double>{v77}));
v519 = (b4) < (static_cast<long long>((16)) - (1));
if (!(v519)) goto block276;
v78 = (((b20) + (1)) < (b47));
goto block277;
block276:
v78 = v519;
block277:
{
bool v79;
bool b8;
bool v526;
b8 = v78;
v526 = (b4) == (static_cast<long long>((16)) - (1));
if (!(v526)) goto block279;
v79 = (((b46)) == 0LL);
goto block280;
block279:
v79 = v526;
block280:
{
bool v80;
if (!(v79)) goto block282;
v80 = ((b47) > (16));
goto block283;
block282:
v80 = v79;
block283:
{
bool b5;
bool b6;
bool b7;
b5 = v80;
b6 = ((b20) == ((b47) - (1)));
b7 = ((gea_arg_0->hoverTarget) == ((300) + (b4)));
if (!(((b16)) != 0LL)) goto block288;
{
bool v81;
v81 = (b8);
if (!(v81)) goto block288;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (((b21) + (44.5)) - (2)), (static_cast<long long>((256)) + (38)), (static_cast<long long>((8)) + (4)), (14), (3), (886282751));
goto block187;
}
block288:
if (!(((b16)) != 0LL)) goto block297;
{
bool v83;
bool v549;
v549 = b5;
if (!(v549)) goto block294;
v83 = v549;
goto block295;
block294:
v83 = (b6);
block295:
{
bool v82;
v82 = v83;
if (!(v82)) goto block297;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_526(gea_arg_1, (((b21) + (44.5)) - (2)), (static_cast<long long>((256)) + (38)), (10), (14), (3), (886282751));
goto block187;
}
}
block297:
if (!(b7)) goto block187;
{
bool v85;
bool v556;
v556 = b8;
if (!(v556)) goto block303;
v85 = v556;
goto block304;
block303:
v85 = (b5);
block304:
{
bool v86;
if (!(v85)) goto block306;
v86 = v85;
goto block307;
block306:
v86 = (b6);
block307:
{
bool v84;
v84 = v86;
if (!(v84)) goto block187;
{
long long v87;
double v561;
long long v562;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v561 = ((b21) + (44.5)) - (1);
v562 = static_cast<long long>((256)) + (40);
if (!(b8)) goto block312;
v87 = (static_cast<long long>((8)) + (2));
goto block313;
block312:
v87 = (8);
block313:
gea_body_fn_decl_f5_526(gea_arg_1, v561, v562, v87, (10), (2), (707936511));
goto block187;
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
block190:
{
long long v88;
double v565;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v565 = gea_arg_0->cycleProgress;
if (!((gea_arg_0->selectedBank) == (0))) goto block315;
v88 = (4120775679);
goto block316;
block315:
v88 = (584314623);
block316:
gea_body_fn_decl_f5_763(gea_arg_1, (34), (374), (560), (10), v565, (4), (320282623), v88);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_830_stable_borrow(gea_arg_1, ("ENV L/R"), (static_cast<long long>((620)) - (4)), (static_cast<long long>((372)) + (11)), (8), (1685095679), (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_763(gea_arg_1, (620), (372), (246), (5), (gea_arg_0->envL), (2), (320282623), (886282751));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_763(gea_arg_1, (620), (static_cast<long long>((372)) + (8)), (246), (5), (gea_arg_0->envR), (2), (320282623), (584314623));
gea_arg_0->dirty = (0);
if (!(static_cast<bool>(gea_arg_0->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_427(gea_arg_0->dirtyRegion);
return;
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
void gea_body_fn_decl_f0_393(const gea::Ref<gea_class_decl_f0_390>& gea_this, gea::Ref<gea_class_decl_f2_654> gea_arg_0, gea::Ref<gea_class_decl_f5_97> gea_arg_1) {
return gea_body_fn_decl_f0_393_stable_borrow(gea_this, gea_arg_0, gea_arg_1);
}
gea::Ref<gea_class_decl_f8_357> gea_body_fn_decl_f10_56(const gea::Ref<gea_class_decl_f10_31>& ) {

return (gea_global_decl_f8_357.construct());
}
gea::Ref<gea_class_decl_f0_390> gea_body_fn_decl_f10_63(const gea::Ref<gea_class_decl_f10_31>& ) {

return (gea_global_decl_f0_390.construct());
}
void gea_body_fn_decl_f10_70(const gea::Ref<gea_class_decl_f10_31>& gea_this) {
long long b0;
b0 = (0);
block1:
if (!(((b0)) < 32LL)) goto block5;
{
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f2_654>>> v2;
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f5_97>>> v4;
v2 = gea_this->states;
gea::runtime::array::push(v2, (((void)((nullptr)), gea::Ref<gea_class_decl_f2_654>{})));
v4 = gea_this->buffers;
gea::runtime::array::push(v4, (((void)((nullptr)), gea::Ref<gea_class_decl_f5_97>{})));
b0 = ((b0) + 1);
goto block1;
}
block5:
return;
}
long long gea_body_fn_decl_f10_178(const gea::Ref<gea_class_decl_f10_31>& gea_this) {
long long b0;
b0 = (0);
block1:
if (!(((b0)) < 32LL)) goto block5;
if (((gea_this->states->readElementAtIndex((b0))) == nullptr)) goto block6;
b0 = ((b0) + 1);
goto block1;
block6:
{
long long v7;
long long v9;
v7 = b0;
gea_this->states->setElementAtIndex(v7, (gea_global_decl_f2_654.construct()));
v9 = b0;
gea_this->buffers->setElementAtIndex(v9, (gea_global_decl_f5_97.construct()));
return (b0);
}
block5:
return (-(1));
}
double gea_body_fn_decl_f10_279(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_1412_stable_borrow(gea_this->controller, b0, (gea_arg_1), (gea_arg_2), (gea::Optional<double>{(gea::bitwiseOr((gea_arg_3), (0)))}));
return (b0->revision);
}
double gea_body_fn_decl_f10_330(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_2744_stable_borrow(gea_this->controller, b0, (gea_arg_1), (gea_arg_2), (gea::Optional<double>{(gea::bitwiseOr((gea_arg_3), (0)))}));
return (b0->revision);
}
double gea_body_fn_decl_f10_381(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_3072_stable_borrow(gea_this->controller, b0);
return (b0->revision);
}
double gea_body_fn_decl_f10_417(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_3161_stable_borrow(gea_this->controller, b0);
return (b0->revision);
}
double gea_body_fn_decl_f10_453(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f8_3196_stable_borrow(gea_this->controller, b0, (gea_arg_1), (gea_arg_2), (gea_arg_3));
return (b0->revision);
}
long long gea_body_fn_decl_f10_501(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_2770(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2));
return (1);
}
long long gea_body_fn_decl_f10_543(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_2534(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2));
return (1);
}
long long gea_body_fn_decl_f10_585(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1748(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea::bitwiseOr((gea_arg_2), (0))), (gea::bitwiseOr((gea_arg_3), (0))), (gea::bitwiseOr((gea_arg_4), (0))), (gea::bitwiseOr((gea_arg_5), (0))), (gea::bitwiseOr((gea_arg_6), (0))), (gea_arg_7), (gea_arg_8));
return (1);
}
long long gea_body_fn_decl_f10_666(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
{
long long v0;
if (!((gea_arg_1) < (0))) goto block5;
v0 = (0);
goto block6;
block5:
v0 = (gea::integerRemainder((gea::bitwiseOr((gea_arg_1), (0))), (32)));
block6:
{
long long b1;
b1 = v0;
if (!((b0->playheadStep) != (b1))) goto block9;
{
double v1;
double v14;
b0->playheadStep = (b1);
v14 = b0->activeLength;
if (!(v14 > (0))) goto block11;
v1 = ((b1) / v14);
goto block12;
block11:
v1 = (0);
block12:
b0->cycleProgress = v1;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_1582(b0);
}
block9:
return (1);
}
}
}
long long gea_body_fn_decl_f10_757(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f2_3374(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2), (gea_arg_3), (gea::bitwiseOr((gea_arg_4), (0))), (gea::bitwiseOr((gea_arg_5), (0))), (gea::bitwiseOr((gea_arg_6), (0))), (gea::bitwiseOr((gea_arg_7), (0))), (gea_arg_8), (gea_arg_9), (gea_arg_10));
return (1);
}
double gea_body_fn_decl_f10_843(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f2_654> b0;
gea::Ref<gea_class_decl_f5_97> b1;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
if ((b0 == nullptr)) goto block4;
{
bool v0;
v0 = ((b1 == nullptr));
if (v0) goto block4;
if (!(static_cast<bool>(gea_this->renderer))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f0_393_stable_borrow(gea_this->renderer, b0, b1);
return (b1->count);
}
block4:
return (0);
}
double gea_body_fn_decl_f10_895(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->dirty);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_924(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->dirtyRegion)->isFull);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_955(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->dirtyRegion)->x0);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_986(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->dirtyRegion)->y0);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f10_1017(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
gea::Ref<gea_class_decl_f4_175> v4;
double v5;
v4 = b0->dirtyRegion;
if (!(static_cast<bool>(v4))) gea::host::throwGetPropertyOfNullish<void>();
v5 = gea_body_fn_decl_f4_474(v4);
v0 = v5;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_1049(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
gea::Ref<gea_class_decl_f4_175> v4;
long long v5;
v4 = b0->dirtyRegion;
if (!(static_cast<bool>(v4))) gea::host::throwGetPropertyOfNullish<void>();
v5 = gea_body_fn_decl_f4_498(v4);
v0 = v5;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_1081(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->events)->count);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_1112(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f2_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v6 = (b0 == nullptr);
if (!(v6)) goto block2;
v0 = v6;
goto block3;
block2:
v0 = (((b1)) < 0LL);
block3:
if (v0) goto block7;
{
bool v1;
long long v9;
const gea::Ref<gea_class_decl_f6_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->types)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f10_1171(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f2_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v6 = (b0 == nullptr);
if (!(v6)) goto block2;
v0 = v6;
goto block3;
block2:
v0 = (((b1)) < 0LL);
block3:
if (v0) goto block7;
{
bool v1;
long long v9;
const gea::Ref<gea_class_decl_f6_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->idA)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f10_1230(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f2_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v6 = (b0 == nullptr);
if (!(v6)) goto block2;
v0 = v6;
goto block3;
block2:
v0 = (((b1)) < 0LL);
block3:
if (v0) goto block7;
{
bool v1;
long long v9;
const gea::Ref<gea_class_decl_f6_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->idB)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f10_1289(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f2_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v6 = (b0 == nullptr);
if (!(v6)) goto block2;
v0 = v6;
goto block3;
block2:
v0 = (((b1)) < 0LL);
block3:
if (v0) goto block7;
{
bool v1;
long long v9;
const gea::Ref<gea_class_decl_f6_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->idC)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
double gea_body_fn_decl_f10_1348(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f2_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v6 = (b0 == nullptr);
if (!(v6)) goto block2;
v0 = v6;
goto block3;
block2:
v0 = (((b1)) < 0LL);
block3:
if (v0) goto block7;
{
bool v1;
long long v9;
const gea::Ref<gea_class_decl_f6_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->valA)->elementAtIndex((b1)));
}
block7:
return (0);
}
double gea_body_fn_decl_f10_1407(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f2_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v6 = (b0 == nullptr);
if (!(v6)) goto block2;
v0 = v6;
goto block3;
block2:
v0 = (((b1)) < 0LL);
block3:
if (v0) goto block7;
{
bool v1;
long long v9;
const gea::Ref<gea_class_decl_f6_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->valB)->elementAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f10_1466(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
{
gea::Ref<gea_class_decl_f6_55> v3;
v3 = b0->events;
if (!(static_cast<bool>(v3))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f6_223(v3);
return (1);
}
}
double gea_body_fn_decl_f10_1499(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f5_97> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->count);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_1528(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
long long v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->opcodes)->elementIntegerAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f10_1584(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
double v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->x)->elementAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f10_1640(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
double v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->y)->elementAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f10_1696(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
double v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->w)->elementAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f10_1752(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
double v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->h)->elementAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f10_1808(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
double v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->p0)->elementAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f10_1864(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
double v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->p1)->elementAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
long long gea_body_fn_decl_f10_1920(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
long long v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->color)->elementIntegerAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
long long gea_body_fn_decl_f10_1976(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
long long v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->color2)->elementIntegerAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
long long gea_body_fn_decl_f10_2032(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
long long v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->textOffset)->elementIntegerAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
long long gea_body_fn_decl_f10_2088(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
long long v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->count)));
if (!(v1)) goto block8;
v2 = ((b0->textLength)->elementIntegerAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f10_2144(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f5_97> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->textArenaUsed);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_2173(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f5_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_139(gea_this, (gea_arg_0)));
b1 = (gea::bitwiseOr((gea_arg_1), (0)));
v7 = !((b0 == nullptr));
if (!(v7)) goto block2;
v0 = (((b1)) >= 0LL);
goto block3;
block2:
v0 = v7;
block3:
{
long long v2;
if (!(v0)) goto block8;
{
bool v1;
v1 = ((b1) < gea::integerBoundLess((b0->textArenaUsed)));
if (!(v1)) goto block8;
v2 = ((b0->textArena)->elementIntegerAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f10_2229(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
double v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f2_2488(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f10_2266(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->selectedBank);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f10_2295(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->chainMode);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f10_2324(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->divisionIndex);
goto block3;
block2:
v0 = (10);
block3:
return v0;
}
double gea_body_fn_decl_f10_2353(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->activeLength);
goto block3;
block2:
v0 = (16);
block3:
return v0;
}
double gea_body_fn_decl_f10_2382(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->bypass);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f10_2411(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->presetIndex);
goto block3;
block2:
v0 = (2);
block3:
return v0;
}
long long gea_body_fn_decl_f10_2440(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f2_2244(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_2477(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f2_2296(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_2514(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f2_2380(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_2551(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f2_2223(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f10_2588(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f2_2317(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (1);
block3:
return v0;
}
double gea_body_fn_decl_f10_2625(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
double v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f2_2338(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (1);
block3:
return v0;
}
double gea_body_fn_decl_f10_2662(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0, double gea_arg_1) {
double v0;
gea::Ref<gea_class_decl_f2_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f10_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
double v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f2_2359(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (-(1));
block3:
return v0;
}
[[maybe_unused]] void gea_body_region_node_f10_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f10_31>()> v0;
gea::CallableObject<double()> v2;
gea::CallableObject<double(double)> v3;
gea::CallableObject<double(double, double, double, double)> v4;
gea::CallableObject<double(double, double, double, double)> v5;
gea::CallableObject<double(double)> v6;
gea::CallableObject<double(double)> v7;
gea::CallableObject<double(double, double, double, double)> v8;
gea::CallableObject<double(double, double, double)> v9;
gea::CallableObject<double(double, double, double)> v10;
gea::CallableObject<double(double, double, double, double, double, double, double, double, double)> v11;
gea::CallableObject<double(double, double)> v12;
gea::CallableObject<double(double, double, double, double, double, double, double, double, double, double, double)> v13;
gea::CallableObject<double(double)> v14;
gea::CallableObject<double(double)> v15;
gea::CallableObject<double(double)> v16;
gea::CallableObject<double(double)> v17;
gea::CallableObject<double(double)> v18;
gea::CallableObject<double(double)> v19;
gea::CallableObject<double(double)> v20;
gea::CallableObject<double(double)> v21;
gea::CallableObject<double(double, double)> v22;
gea::CallableObject<double(double, double)> v23;
gea::CallableObject<double(double, double)> v24;
gea::CallableObject<double(double, double)> v25;
gea::CallableObject<double(double, double)> v26;
gea::CallableObject<double(double, double)> v27;
gea::CallableObject<double(double)> v28;
gea::CallableObject<double(double)> v29;
gea::CallableObject<double(double, double)> v30;
gea::CallableObject<double(double, double)> v31;
gea::CallableObject<double(double, double)> v32;
gea::CallableObject<double(double, double)> v33;
gea::CallableObject<double(double, double)> v34;
gea::CallableObject<double(double, double)> v35;
gea::CallableObject<double(double, double)> v36;
gea::CallableObject<double(double, double)> v37;
gea::CallableObject<double(double, double)> v38;
gea::CallableObject<double(double, double)> v39;
gea::CallableObject<double(double, double)> v40;
gea::CallableObject<double(double)> v41;
gea::CallableObject<double(double, double)> v42;
gea::CallableObject<double(double, double)> v43;
gea::CallableObject<double(double)> v44;
gea::CallableObject<double(double)> v45;
gea::CallableObject<double(double)> v46;
gea::CallableObject<double(double)> v47;
gea::CallableObject<double(double)> v48;
gea::CallableObject<double(double)> v49;
gea::CallableObject<double(double, double)> v50;
gea::CallableObject<double(double, double)> v51;
gea::CallableObject<double(double, double)> v52;
gea::CallableObject<double(double, double)> v53;
gea::CallableObject<double(double, double)> v54;
gea::CallableObject<double(double, double)> v55;
gea::CallableObject<double(double, double)> v56;
gea::Ref<gea_record_type_403> v57;
gea_global_decl_f10_28 = (32);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f10_31>()>{&gea_construct_decl_f10_31_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f10_31>()};
gea_global_decl_f10_31 = std::move(v0);
gea_global_decl_f10_2702 = (gea_global_decl_f10_31.construct());
v2 = gea::CallableObject<double()>{&gea_body_fn_decl_f10_2714_thunk, nullptr};
v3 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_2723_thunk, nullptr};
v4 = gea::CallableObject<double(double, double, double, double)>{&gea_body_fn_decl_f10_2736_thunk, nullptr};
v5 = gea::CallableObject<double(double, double, double, double)>{&gea_body_fn_decl_f10_2761_thunk, nullptr};
v6 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_2786_thunk, nullptr};
v7 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_2799_thunk, nullptr};
v8 = gea::CallableObject<double(double, double, double, double)>{&gea_body_fn_decl_f10_2812_thunk, nullptr};
v9 = gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f10_2837_thunk, nullptr};
v10 = gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f10_2858_thunk, nullptr};
v11 = gea::CallableObject<double(double, double, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f10_2879_thunk, nullptr};
v12 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_2924_thunk, nullptr};
v13 = gea::CallableObject<double(double, double, double, double, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f10_2941_thunk, nullptr};
v14 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_2994_thunk, nullptr};
v15 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3007_thunk, nullptr};
v16 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3020_thunk, nullptr};
v17 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3033_thunk, nullptr};
v18 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3046_thunk, nullptr};
v19 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3059_thunk, nullptr};
v20 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3072_thunk, nullptr};
v21 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3085_thunk, nullptr};
v22 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3098_thunk, nullptr};
v23 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3115_thunk, nullptr};
v24 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3132_thunk, nullptr};
v25 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3149_thunk, nullptr};
v26 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3166_thunk, nullptr};
v27 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3183_thunk, nullptr};
v28 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3200_thunk, nullptr};
v29 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3213_thunk, nullptr};
v30 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3226_thunk, nullptr};
v31 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3243_thunk, nullptr};
v32 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3260_thunk, nullptr};
v33 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3277_thunk, nullptr};
v34 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3294_thunk, nullptr};
v35 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3311_thunk, nullptr};
v36 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3328_thunk, nullptr};
v37 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3345_thunk, nullptr};
v38 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3362_thunk, nullptr};
v39 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3379_thunk, nullptr};
v40 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3396_thunk, nullptr};
v41 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3413_thunk, nullptr};
v42 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3426_thunk, nullptr};
v43 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3443_thunk, nullptr};
v44 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3460_thunk, nullptr};
v45 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3473_thunk, nullptr};
v46 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3486_thunk, nullptr};
v47 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3499_thunk, nullptr};
v48 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3512_thunk, nullptr};
v49 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f10_3525_thunk, nullptr};
v50 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3538_thunk, nullptr};
v51 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3555_thunk, nullptr};
v52 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3572_thunk, nullptr};
v53 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3589_thunk, nullptr};
v54 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3606_thunk, nullptr};
v55 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3623_thunk, nullptr};
v56 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f10_3640_thunk, nullptr};
v57 = gea::makeRef<gea_record_type_403>();
v57->morse_ui_create = std::move(v2);
v57->morse_ui_destroy = std::move(v3);
v57->morse_ui_pointer_down = std::move(v4);
v57->morse_ui_pointer_move = std::move(v5);
v57->morse_ui_pointer_up = std::move(v6);
v57->morse_ui_pointer_cancel = std::move(v7);
v57->morse_ui_wheel = std::move(v8);
v57->morse_ui_set_host_param = std::move(v9);
v57->morse_ui_set_knob = std::move(v10);
v57->morse_ui_sync_step = std::move(v11);
v57->morse_ui_set_playhead = std::move(v12);
v57->morse_ui_update_telemetry = std::move(v13);
v57->morse_ui_render = std::move(v14);
v57->morse_ui_is_dirty = std::move(v15);
v57->morse_ui_dirty_is_full = std::move(v16);
v57->morse_ui_dirty_x = std::move(v17);
v57->morse_ui_dirty_y = std::move(v18);
v57->morse_ui_dirty_w = std::move(v19);
v57->morse_ui_dirty_h = std::move(v20);
v57->morse_ui_event_count = std::move(v21);
v57->morse_ui_event_type = std::move(v22);
v57->morse_ui_event_id_a = std::move(v23);
v57->morse_ui_event_id_b = std::move(v24);
v57->morse_ui_event_id_c = std::move(v25);
v57->morse_ui_event_val_a = std::move(v26);
v57->morse_ui_event_val_b = std::move(v27);
v57->morse_ui_events_clear = std::move(v28);
v57->morse_ui_cmd_count = std::move(v29);
v57->morse_ui_cmd_opcode = std::move(v30);
v57->morse_ui_cmd_x = std::move(v31);
v57->morse_ui_cmd_y = std::move(v32);
v57->morse_ui_cmd_w = std::move(v33);
v57->morse_ui_cmd_h = std::move(v34);
v57->morse_ui_cmd_p0 = std::move(v35);
v57->morse_ui_cmd_p1 = std::move(v36);
v57->morse_ui_cmd_color = std::move(v37);
v57->morse_ui_cmd_color2 = std::move(v38);
v57->morse_ui_cmd_text_offset = std::move(v39);
v57->morse_ui_cmd_text_length = std::move(v40);
v57->morse_ui_text_arena_used = std::move(v41);
v57->morse_ui_text_arena_char = std::move(v42);
v57->morse_ui_get_knob = std::move(v43);
v57->morse_ui_get_bank = std::move(v44);
v57->morse_ui_get_chain = std::move(v45);
v57->morse_ui_get_division = std::move(v46);
v57->morse_ui_get_length = std::move(v47);
v57->morse_ui_get_bypass = std::move(v48);
v57->morse_ui_get_preset = std::move(v49);
v57->morse_ui_get_step_mode = std::move(v50);
v57->morse_ui_get_step_tie = std::move(v51);
v57->morse_ui_get_step_staccato = std::move(v52);
v57->morse_ui_get_step_enabled = std::move(v53);
v57->morse_ui_get_step_ratchet = std::move(v54);
v57->morse_ui_get_step_level = std::move(v55);
v57->morse_ui_get_step_gate_override = std::move(v56);
gea_global_decl_f10_2709 = std::move(v57);
gea_global_decl_f10_3657 = (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((0)))));
if (!(((gea_global_decl_f10_3657->length())) > 0LL)) goto block3;
{
gea::Ref<gea_record_type_403> v61;
long long b0;
gea::Ref<gea_record_type_403> v63;
gea::Ref<gea_record_type_403> v65;
gea::Ref<gea_record_type_403> v67;
gea::Ref<gea_record_type_403> v69;
gea::Ref<gea_record_type_403> v71;
gea::Ref<gea_record_type_403> v73;
gea::Ref<gea_record_type_403> v75;
gea::Ref<gea_record_type_403> v77;
gea::Ref<gea_record_type_403> v80;
gea::Ref<gea_record_type_403> v82;
gea::Ref<gea_record_type_403> v85;
double v87;
gea::Ref<gea_record_type_403> v88;
double v90;
double v91;
gea::Ref<gea_record_type_403> v92;
long long v94;
double v95;
gea::Ref<gea_record_type_403> v96;
long long v98;
double v99;
gea::Ref<gea_record_type_403> v100;
long long v102;
double v103;
gea::Ref<gea_record_type_403> v104;
double v106;
double v107;
gea::Ref<gea_record_type_403> v108;
long long v110;
double v111;
gea::Ref<gea_record_type_403> v112;
double v114;
double v115;
gea::Ref<gea_record_type_403> v116;
long long v118;
double v119;
gea::Ref<gea_record_type_403> v120;
long long v122;
double v123;
gea::Ref<gea_record_type_403> v124;
long long v126;
double v127;
gea::Ref<gea_record_type_403> v128;
long long v130;
double v131;
gea::Ref<gea_record_type_403> v132;
double v134;
double v135;
gea::Ref<gea_record_type_403> v136;
double v138;
double v139;
gea::Ref<gea_record_type_403> v140;
long long v142;
double v143;
gea::Ref<gea_record_type_403> v144;
double v146;
double v147;
gea::Ref<gea_record_type_403> v148;
long long v150;
double v151;
gea::Ref<gea_record_type_403> v152;
double v154;
double v155;
gea::Ref<gea_record_type_403> v156;
double v158;
double v159;
gea::Ref<gea_record_type_403> v160;
double v162;
double v163;
gea::Ref<gea_record_type_403> v164;
double v166;
double v167;
gea::Ref<gea_record_type_403> v168;
double v170;
double v171;
gea::Ref<gea_record_type_403> v172;
double v174;
double v175;
gea::Ref<gea_record_type_403> v176;
long long v178;
double v179;
gea::Ref<gea_record_type_403> v180;
long long v182;
double v183;
gea::Ref<gea_record_type_403> v184;
long long v186;
double v187;
gea::Ref<gea_record_type_403> v188;
long long v190;
double v191;
gea::Ref<gea_record_type_403> v192;
double v194;
double v195;
gea::Ref<gea_record_type_403> v196;
long long v198;
double v199;
gea::Ref<gea_record_type_403> v200;
double v202;
double v203;
gea::Ref<gea_record_type_403> v204;
double v206;
double v207;
gea::Ref<gea_record_type_403> v208;
double v210;
double v211;
gea::Ref<gea_record_type_403> v212;
double v214;
double v215;
gea::Ref<gea_record_type_403> v216;
double v218;
double v219;
gea::Ref<gea_record_type_403> v220;
double v222;
double v223;
gea::Ref<gea_record_type_403> v224;
double v226;
double v227;
gea::Ref<gea_record_type_403> v228;
long long v230;
double v231;
gea::Ref<gea_record_type_403> v232;
long long v234;
double v235;
gea::Ref<gea_record_type_403> v236;
long long v238;
double v239;
gea::Ref<gea_record_type_403> v240;
long long v242;
double v243;
gea::Ref<gea_record_type_403> v244;
long long v246;
double v247;
gea::Ref<gea_record_type_403> v248;
double v250;
double v251;
gea::Ref<gea_record_type_403> v252;
double v254;
double v255;
gea::Ref<gea_record_type_403> v256;
long long v258;
double b1;
v61 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v61))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea::requireIntegralCallResult(gea_body_fn_decl_f10_2714(), 33LL));
v63 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v63))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2736((b0), (0), (0), (0));
v65 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v65))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2761((b0), (0), (0), (0));
v67 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v67))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2786((b0));
v69 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v69))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2799((b0));
v71 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v71))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2812((b0), (0), (0), (0));
v73 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v73))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2837((b0), (108), (0.5));
v75 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v75))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2858((b0), (0), (0.5));
v77 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v77))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2879((b0), (0), (0), (0), (1), (0), (1), (1), (-(1)));
v80 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v80))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2924((b0), (0));
v82 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v82))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f10_2941((b0), (0), (0), (0), (0), (-(1)), (0), (0), (120), (0), (0));
v85 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v85))) gea::host::throwGetPropertyOfNullish<void>();
v87 = gea_body_fn_decl_f10_2994((b0));
v88 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v88))) gea::host::throwGetPropertyOfNullish<void>();
v90 = gea_body_fn_decl_f10_3007((b0));
v91 = v87 + v90;
v92 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v92))) gea::host::throwGetPropertyOfNullish<void>();
v94 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3020((b0)), 1LL);
v95 = v91 + v94;
v96 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v96))) gea::host::throwGetPropertyOfNullish<void>();
v98 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3033((b0)), 282LL);
v99 = v95 + v98;
v100 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v100))) gea::host::throwGetPropertyOfNullish<void>();
v102 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3046((b0)), 266LL);
v103 = v99 + v102;
v104 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v104))) gea::host::throwGetPropertyOfNullish<void>();
v106 = gea_body_fn_decl_f10_3059((b0));
v107 = v103 + v106;
v108 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v108))) gea::host::throwGetPropertyOfNullish<void>();
v110 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3072((b0)), 718LL);
v111 = v107 + v110;
v112 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v112))) gea::host::throwGetPropertyOfNullish<void>();
v114 = gea_body_fn_decl_f10_3085((b0));
v115 = v111 + v114;
v116 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v116))) gea::host::throwGetPropertyOfNullish<void>();
v118 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3098((b0), (0)), 2147483648LL);
v119 = v115 + v118;
v120 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v120))) gea::host::throwGetPropertyOfNullish<void>();
v122 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3115((b0), (0)), 2147483648LL);
v123 = v119 + v122;
v124 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v124))) gea::host::throwGetPropertyOfNullish<void>();
v126 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3132((b0), (0)), 2147483648LL);
v127 = v123 + v126;
v128 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v128))) gea::host::throwGetPropertyOfNullish<void>();
v130 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3149((b0), (0)), 2147483648LL);
v131 = v127 + v130;
v132 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v132))) gea::host::throwGetPropertyOfNullish<void>();
v134 = gea_body_fn_decl_f10_3166((b0), (0));
v135 = v131 + v134;
v136 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v136))) gea::host::throwGetPropertyOfNullish<void>();
v138 = gea_body_fn_decl_f10_3183((b0), (0));
v139 = v135 + v138;
v140 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v140))) gea::host::throwGetPropertyOfNullish<void>();
v142 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3200((b0)), 1LL);
v143 = v139 + v142;
v144 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v144))) gea::host::throwGetPropertyOfNullish<void>();
v146 = gea_body_fn_decl_f10_3213((b0));
v147 = v143 + v146;
v148 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v148))) gea::host::throwGetPropertyOfNullish<void>();
v150 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3226((b0), (0)), 2147483648LL);
v151 = v147 + v150;
v152 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v152))) gea::host::throwGetPropertyOfNullish<void>();
v154 = gea_body_fn_decl_f10_3243((b0), (0));
v155 = v151 + v154;
v156 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v156))) gea::host::throwGetPropertyOfNullish<void>();
v158 = gea_body_fn_decl_f10_3260((b0), (0));
v159 = v155 + v158;
v160 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v160))) gea::host::throwGetPropertyOfNullish<void>();
v162 = gea_body_fn_decl_f10_3277((b0), (0));
v163 = v159 + v162;
v164 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v164))) gea::host::throwGetPropertyOfNullish<void>();
v166 = gea_body_fn_decl_f10_3294((b0), (0));
v167 = v163 + v166;
v168 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v168))) gea::host::throwGetPropertyOfNullish<void>();
v170 = gea_body_fn_decl_f10_3311((b0), (0));
v171 = v167 + v170;
v172 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v172))) gea::host::throwGetPropertyOfNullish<void>();
v174 = gea_body_fn_decl_f10_3328((b0), (0));
v175 = v171 + v174;
v176 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v176))) gea::host::throwGetPropertyOfNullish<void>();
v178 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3345((b0), (0)), 4294967295LL);
v179 = v175 + v178;
v180 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v180))) gea::host::throwGetPropertyOfNullish<void>();
v182 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3362((b0), (0)), 4294967295LL);
v183 = v179 + v182;
v184 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v184))) gea::host::throwGetPropertyOfNullish<void>();
v186 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3379((b0), (0)), 2147483648LL);
v187 = v183 + v186;
v188 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v188))) gea::host::throwGetPropertyOfNullish<void>();
v190 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3396((b0), (0)), 2147483648LL);
v191 = v187 + v190;
v192 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v192))) gea::host::throwGetPropertyOfNullish<void>();
v194 = gea_body_fn_decl_f10_3413((b0));
v195 = v191 + v194;
v196 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v196))) gea::host::throwGetPropertyOfNullish<void>();
v198 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3426((b0), (0)), 255LL);
v199 = v195 + v198;
v200 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v200))) gea::host::throwGetPropertyOfNullish<void>();
v202 = gea_body_fn_decl_f10_3443((b0), (0));
v203 = v199 + v202;
v204 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v204))) gea::host::throwGetPropertyOfNullish<void>();
v206 = gea_body_fn_decl_f10_3460((b0));
v207 = v203 + v206;
v208 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v208))) gea::host::throwGetPropertyOfNullish<void>();
v210 = gea_body_fn_decl_f10_3473((b0));
v211 = v207 + v210;
v212 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v212))) gea::host::throwGetPropertyOfNullish<void>();
v214 = gea_body_fn_decl_f10_3486((b0));
v215 = v211 + v214;
v216 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v216))) gea::host::throwGetPropertyOfNullish<void>();
v218 = gea_body_fn_decl_f10_3499((b0));
v219 = v215 + v218;
v220 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v220))) gea::host::throwGetPropertyOfNullish<void>();
v222 = gea_body_fn_decl_f10_3512((b0));
v223 = v219 + v222;
v224 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v224))) gea::host::throwGetPropertyOfNullish<void>();
v226 = gea_body_fn_decl_f10_3525((b0));
v227 = v223 + v226;
v228 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v228))) gea::host::throwGetPropertyOfNullish<void>();
v230 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3538((b0), (0)), 2LL);
v231 = v227 + v230;
v232 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v232))) gea::host::throwGetPropertyOfNullish<void>();
v234 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3555((b0), (0)), 255LL);
v235 = v231 + v234;
v236 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v236))) gea::host::throwGetPropertyOfNullish<void>();
v238 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3572((b0), (0)), 1LL);
v239 = v235 + v238;
v240 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v240))) gea::host::throwGetPropertyOfNullish<void>();
v242 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3589((b0), (0)), 255LL);
v243 = v239 + v242;
v244 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v244))) gea::host::throwGetPropertyOfNullish<void>();
v246 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_3606((b0), (0)), 255LL);
v247 = v243 + v246;
v248 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v248))) gea::host::throwGetPropertyOfNullish<void>();
v250 = gea_body_fn_decl_f10_3623((b0), (0));
v251 = v247 + v250;
v252 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v252))) gea::host::throwGetPropertyOfNullish<void>();
v254 = gea_body_fn_decl_f10_3640((b0), (0));
v255 = v251 + v254;
v256 = gea_global_decl_f10_2709;
if (!(static_cast<bool>(v256))) gea::host::throwGetPropertyOfNullish<void>();
v258 = gea::requireIntegralCallResult(gea_body_fn_decl_f10_2723((b0)), 1LL);
b1 = (v255 + v258);
gea::host::console::log(std::string(gea::host::console::inspect(static_cast<double>((b1)))));
}
block3:
return;
}
double gea_body_fn_decl_f10_2714() {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_178(v0));
}
double gea_body_fn_decl_f10_2723(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_230(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_2736(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_279(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f10_2761(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_330(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f10_2786(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_381(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_2799(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_417(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_2812(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_453(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f10_2837(double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_501(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2)));
}
double gea_body_fn_decl_f10_2858(double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_543(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2)));
}
double gea_body_fn_decl_f10_2879(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_585(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (gea_arg_5), (gea_arg_6), (gea_arg_7), (gea_arg_8)));
}
double gea_body_fn_decl_f10_2924(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_666(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_2941(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_757(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (gea_arg_5), (gea_arg_6), (gea_arg_7), (gea_arg_8), (gea_arg_9), (gea_arg_10)));
}
double gea_body_fn_decl_f10_2994(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_843(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3007(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_895(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3020(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_924(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3033(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_955(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3046(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_986(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3059(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1017(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3072(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1049(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3085(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1081(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3098(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1112(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3115(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1171(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3132(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1230(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3149(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1289(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3166(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1348(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3183(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1407(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3200(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1466(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3213(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1499(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3226(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1528(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3243(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1584(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3260(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1640(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3277(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1696(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3294(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1752(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3311(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1808(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3328(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1864(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3345(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1920(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3362(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_1976(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3379(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2032(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3396(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2088(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3413(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2144(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3426(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2173(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3443(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2229(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3460(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2266(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3473(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2295(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3486(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2324(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3499(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2353(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3512(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2382(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3525(double gea_arg_0) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2411(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f10_3538(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2440(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3555(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2477(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3572(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2514(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3589(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2551(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3606(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2588(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3623(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2625(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f10_3640(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f10_31> v0;
v0 = gea_global_decl_f10_2702;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f10_2662(v0, (gea_arg_0), (gea_arg_1)));
}
void gea_body_fn_decl_f4_208(const gea::Ref<gea_class_decl_f4_175>& gea_this, long long gea_arg_0, long long gea_arg_1) {
long long b0;
long long b1;
b0 = gea_arg_0;
b1 = gea_arg_1;
gea_this->hasDirty = (1);
gea_this->isFull = (1);
gea_this->x0 = (0);
gea_this->y0 = (0);
gea_this->x1 = (b0);
gea_this->y1 = (b1);
return;
}
void gea_body_fn_decl_f4_261(const gea::Ref<gea_class_decl_f4_175>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_3;
if ((gea_arg_2) <= (0)) goto block4;
{
bool v0;
v0 = (((b2)) <= 0LL);
if (v0) goto block4;
if (!(((gea_this->hasDirty)) == 0LL)) goto block9;
gea_this->hasDirty = (1);
gea_this->isFull = (0);
gea_this->x0 = (b0);
gea_this->y0 = (b1);
gea_this->x1 = ((b0) + (gea_arg_2));
gea_this->y1 = ((b1) + (b2));
return;
block9:
if (!(((gea_this->isFull)) != 0LL)) goto block12;
return;
block12:
{
double b3;
long long b4;
b3 = ((b0) + (gea_arg_2));
b4 = ((b1) + (b2));
if (!((b0) < (gea_this->x0))) goto block15;
gea_this->x0 = (b0);
block15:
if (!((b1) < (gea_this->y0))) goto block18;
gea_this->y0 = (b1);
block18:
if (!((b3) > (gea_this->x1))) goto block21;
gea_this->x1 = (b3);
block21:
if (!((b4) > (gea_this->y1))) goto block24;
gea_this->y1 = (b4);
block24:
return;
}
}
block4:
return;
}
void gea_body_fn_decl_f4_427(const gea::Ref<gea_class_decl_f4_175>& gea_this) {

gea_this->hasDirty = (0);
gea_this->isFull = (0);
gea_this->x0 = (0);
gea_this->y0 = (0);
gea_this->x1 = (0);
gea_this->y1 = (0);
return;
}
double gea_body_fn_decl_f4_474(const gea::Ref<gea_class_decl_f4_175>& gea_this) {
double v0;
if (!(((gea_this->hasDirty)) != 0LL)) goto block2;
v0 = ((gea_this->x1) - (gea_this->x0));
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f4_498(const gea::Ref<gea_class_decl_f4_175>& gea_this) {
long long v0;
if (!(((gea_this->hasDirty)) != 0LL)) goto block2;
v0 = ((gea_this->y1) - (gea_this->y0));
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
void gea_body_fn_decl_f6_111(const gea::Ref<gea_class_decl_f6_55>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_3;
b2 = (gea_this->count);
if (!(((b2)) >= 128LL)) goto block3;
return;
block3:
gea_this->types->setElementIntegerAtIndex((b2), (gea::integerBitwiseOr((b0), (0))));
gea_this->idA->setElementIntegerAtIndex((b2), (gea::bitwiseOr((gea_arg_1), (0))));
gea_this->idB->setElementIntegerAtIndex((b2), (gea::bitwiseOr((gea_arg_2), (0))));
gea_this->idC->setElementIntegerAtIndex((b2), (gea::integerBitwiseOr((b1), (0))));
gea_this->valA->setElementAtIndex((b2), (gea_arg_4));
gea_this->valB->setElementAtIndex((b2), (gea_arg_5));
gea_this->count = ((b2) + (1));
return;
}
void gea_body_fn_decl_f6_223(const gea::Ref<gea_class_decl_f6_55>& gea_this) {

gea_this->count = (0);
return;
}
double gea_body_fn_decl_f2_922(const gea::Ref<gea_class_decl_f2_654>& gea_this) {
double v0;
if (!((gea_this->hostSyncActive) != (0))) goto block2;
v0 = (gea_this->effectiveBpm);
goto block3;
block2:
v0 = (gea_this->internalBpm);
block3:
return v0;
}
double gea_body_fn_decl_f2_1634(const gea::Ref<gea_class_decl_f2_654>& gea_this) {

return (gea_this->activeLength);
}
long long gea_body_fn_decl_f2_1712(const gea::Ref<gea_class_decl_f2_654>& gea_this) {
long long v0;
if (!((gea_this->gridPage) == (1))) goto block2;
v0 = (16);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f2_1729(const gea::Ref<gea_class_decl_f2_654>& gea_this) {
double v0;
if (!((gea_this->stereoMode) == (3))) goto block2;
v0 = (gea_this->editingChannel);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f2_2488(const gea::Ref<gea_class_decl_f2_654>& gea_this, double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
return (gea_this->depth);
block3:
if (!((gea_arg_0) == (1))) goto block6;
return (gea_this->gate);
block6:
if (!((gea_arg_0) == (2))) goto block9;
return (gea_this->mix);
block9:
if (!((gea_arg_0) == (3))) goto block12;
return (gea_this->swing);
block12:
return (0);
}
double gea_body_fn_decl_f1_72(const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_0, double gea_arg_1, double gea_arg_2) {
long long b0;
double v0;
double v1;
int32_t* gea_dense_0;
bool gea_dense_ok_0;
b0 = (0);
v0 = gea_arg_1;
v1 = gea_arg_2;
gea_dense_0 = gea_arg_0->data();
gea_dense_ok_0 = gea::denseIndexWindow(gea_arg_0->size(), b0, 0, v0, 1, false, false);
block1:
if (!((b0) < gea::integerBoundLess(v0))) goto block5;
if (((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<int32_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b0))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b0))))) == v1) goto block6;
b0 = ((b0) + 1);
goto block1;
block6:
return (gea_arg_1);
block5:
if (!(gea::integerBoundGreater((gea_arg_1)) < (gea_arg_0->length()))) goto block11;
gea_arg_0->setElement((gea_arg_1), (gea_arg_2));
return ((gea_arg_1) + (1));
block11:
return (gea_arg_1);
}
void gea_body_fn_decl_f5_219(const gea::Ref<gea_class_decl_f5_97>& gea_this) {

gea_this->count = (0);
gea_this->textArenaUsed = (0);
return;
}
void gea_body_fn_decl_f5_238(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, long long gea_arg_7, double gea_arg_8, long long gea_arg_9, double gea_arg_10, long long gea_arg_11) {
long long b0;
long long b1;
long long b2;
long long b3;
double b4;
b0 = gea_arg_0;
b1 = gea_arg_7;
b2 = gea_arg_9;
b3 = gea_arg_11;
b4 = (gea_this->count);
if (!((b4) >= (gea_this->capacity))) goto block3;
return;
block3:
gea_this->opcodes->setElement((b4), (b0));
gea_this->x->setElement((b4), (gea_arg_1));
gea_this->y->setElement((b4), (gea_arg_2));
gea_this->w->setElement((b4), (gea_arg_3));
gea_this->h->setElement((b4), (gea_arg_4));
gea_this->p0->setElement((b4), (gea_arg_5));
gea_this->p1->setElement((b4), (gea_arg_6));
gea_this->p2->setElement((b4), (b1));
gea_this->color->setElement((b4), (gea::unsignedRightShift((gea_arg_8), (0))));
gea_this->color2->setElement((b4), (gea::integerUnsignedRightShift((b2), (0))));
gea_this->textOffset->setElement((b4), (gea_arg_10));
gea_this->textLength->setElement((b4), (b3));
gea_this->count = ((b4) + (1));
return;
}
[[maybe_unused]] void gea_body_region_node_f7_SourceFile_0_module_body() {
double v3;
double v5;
gea_global_decl_f7_31 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f7_31_thunk, nullptr});
gea_global_decl_f7_84 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double, std::string, double, double, double, gea::Optional<double>, gea::Optional<double>, gea::Optional<double>)>{&gea_body_fn_decl_f7_84_thunk, nullptr});
gea_global_decl_f7_182 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double, std::string, std::string, double, double, double, double, double, double, bool)>{&gea_body_fn_decl_f7_182_thunk, nullptr});
v3 = gea::host::Math::PI;
gea_global_decl_f7_12 = (gea::float64Product((0.75) * v3));
v5 = gea::host::Math::PI;
gea_global_decl_f7_23 = (gea::float64Product((1.5) * v5));
return;
}
gea::Ref<gea_class_decl_f2_654> gea_body_fn_decl_f10_100(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
long long b0;
b0 = (gea::bitwiseOr((gea_arg_0), (0)));
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
return (gea_this->states->readElementAtIndex((b0)));
}
block4:
return (((void)((nullptr)), gea::Ref<gea_class_decl_f2_654>{}));
}
gea::Ref<gea_class_decl_f5_97> gea_body_fn_decl_f10_139(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
long long b0;
b0 = (gea::bitwiseOr((gea_arg_0), (0)));
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
return (gea_this->buffers->readElementAtIndex((b0)));
}
block4:
return (((void)((nullptr)), gea::Ref<gea_class_decl_f5_97>{}));
}
long long gea_body_fn_decl_f10_230(const gea::Ref<gea_class_decl_f10_31>& gea_this, double gea_arg_0) {
long long b0;
b0 = (gea::bitwiseOr((gea_arg_0), (0)));
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
gea_this->states->setElementAtIndex((b0), (((void)((nullptr)), gea::Ref<gea_class_decl_f2_654>{})));
gea_this->buffers->setElementAtIndex((b0), (((void)((nullptr)), gea::Ref<gea_class_decl_f5_97>{})));
return (1);
}
block4:
return (0);
}
double gea_body_fn_decl_f4_16(double gea_arg_0) {

if (!((gea_arg_0) < (0))) goto block3;
return (0);
block3:
if (!((gea_arg_0) > (1))) goto block6;
return (1);
block6:
return (gea_arg_0);
}
double gea_body_fn_decl_f4_40(double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
long long b0;
b0 = gea_arg_2;
if (!((gea_arg_0) < (gea_arg_1))) goto block3;
return (gea_arg_1);
block3:
if (!(gea::integerBoundLess((gea_arg_0)) > (b0))) goto block6;
return (b0);
block6:
return (gea_arg_0);
}
bool gea_body_fn_decl_f4_70(double gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5) {
bool v0;
long long b0;
long long b1;
bool v5;
b0 = gea_arg_3;
b1 = gea_arg_5;
v5 = (gea_arg_0) >= (gea_arg_2);
if (!(v5)) goto block2;
v0 = ((gea_arg_0) <= ((gea_arg_2) + (gea_arg_4)));
goto block3;
block2:
v0 = v5;
block3:
{
bool v1;
if (!(v0)) goto block5;
v1 = (gea::integerBoundLessEqual((gea_arg_1)) >= (b0));
goto block6;
block5:
v1 = v0;
block6:
{
bool v2;
if (!(v1)) goto block8;
v2 = (gea::integerBoundGreaterEqual((gea_arg_1)) <= ((b0) + (b1)));
goto block9;
block8:
v2 = v1;
block9:
return v2;
}
}
}
bool gea_body_fn_decl_f4_122(double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
long long b0;
long long b1;
long long b2;
double b3;
double b4;
b0 = gea_arg_2;
b1 = gea_arg_3;
b2 = gea_arg_4;
b3 = ((gea_arg_0) - (b0));
b4 = ((gea_arg_1) - (b1));
return (gea::integerBoundGreaterEqual(((gea::float64Product((b3) * (b3))) + (gea::float64Product((b4) * (b4))))) <= ((b2) * (b2)));
}
[[maybe_unused]] void gea_body_region_node_f6_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f6_55>()> v0;
gea_global_decl_f6_10 = (1);
gea_global_decl_f6_16 = (2);
gea_global_decl_f6_22 = (3);
gea_global_decl_f6_28 = (4);
gea_global_decl_f6_34 = (5);
gea_global_decl_f6_40 = (6);
gea_global_decl_f6_46 = (7);
gea_global_decl_f6_52 = (128);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f6_55>()>{&gea_construct_decl_f6_55_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f6_55>()};
gea_global_decl_f6_55 = std::move(v0);
return;
}
[[maybe_unused]] void gea_body_region_node_f9_SourceFile_0_module_body() {

gea_global_decl_f9_882 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_882_thunk, nullptr});
gea_global_decl_f9_913 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_913_thunk, nullptr});
gea_global_decl_f9_9 = (900);
gea_global_decl_f9_15 = (420);
gea_global_decl_f9_45 = (54);
gea_global_decl_f9_51 = (216);
gea_global_decl_f9_57 = (12);
gea_global_decl_f9_63 = (26);
gea_global_decl_f9_69 = (30);
gea_global_decl_f9_75 = (246);
gea_global_decl_f9_81 = (12);
gea_global_decl_f9_87 = (184);
gea_global_decl_f9_93 = (30);
gea_global_decl_f9_99 = (434);
gea_global_decl_f9_105 = (12);
gea_global_decl_f9_111 = (26);
gea_global_decl_f9_117 = (30);
gea_global_decl_f9_123 = (492);
gea_global_decl_f9_129 = (12);
gea_global_decl_f9_135 = (54);
gea_global_decl_f9_141 = (30);
gea_global_decl_f9_147 = (550);
gea_global_decl_f9_153 = (12);
gea_global_decl_f9_159 = (54);
gea_global_decl_f9_165 = (30);
gea_global_decl_f9_171 = (616);
gea_global_decl_f9_177 = (12);
gea_global_decl_f9_183 = (86);
gea_global_decl_f9_189 = (30);
gea_global_decl_f9_195 = (710);
gea_global_decl_f9_201 = (12);
gea_global_decl_f9_207 = (54);
gea_global_decl_f9_213 = (30);
gea_global_decl_f9_219 = (776);
gea_global_decl_f9_225 = (12);
gea_global_decl_f9_231 = (104);
gea_global_decl_f9_237 = (30);
gea_global_decl_f9_243 = (20);
gea_global_decl_f9_249 = (66);
gea_global_decl_f9_255 = (248);
gea_global_decl_f9_261 = (140);
gea_global_decl_f9_267 = (176);
gea_global_decl_f9_273 = (76);
gea_global_decl_f9_279 = (80);
gea_global_decl_f9_285 = (24);
gea_global_decl_f9_291 = (34);
gea_global_decl_f9_297 = (106);
gea_global_decl_f9_303 = (112);
gea_global_decl_f9_309 = (40);
gea_global_decl_f9_315 = (154);
gea_global_decl_f9_321 = (106);
gea_global_decl_f9_327 = (102);
gea_global_decl_f9_333 = (40);
gea_global_decl_f9_339 = (154);
gea_global_decl_f9_345 = (160);
gea_global_decl_f9_351 = (28);
gea_global_decl_f9_357 = (28);
gea_global_decl_f9_363 = (186);
gea_global_decl_f9_369 = (160);
gea_global_decl_f9_375 = (36);
gea_global_decl_f9_381 = (28);
gea_global_decl_f9_387 = (226);
gea_global_decl_f9_393 = (160);
gea_global_decl_f9_399 = (28);
gea_global_decl_f9_405 = (28);
gea_global_decl_f9_411 = (282);
gea_global_decl_f9_417 = (66);
gea_global_decl_f9_423 = (598);
gea_global_decl_f9_429 = (140);
gea_global_decl_f9_435 = (146);
gea_global_decl_f9_441 = (28);
gea_global_decl_f9_447 = (38);
gea_global_decl_f9_453 = (357);
gea_global_decl_f9_459 = (507);
gea_global_decl_f9_465 = (657);
gea_global_decl_f9_471 = (807);
gea_global_decl_f9_477 = (20);
gea_global_decl_f9_483 = (218);
gea_global_decl_f9_489 = (860);
gea_global_decl_f9_495 = (186);
gea_global_decl_f9_501 = (336);
gea_global_decl_f9_507 = (224);
gea_global_decl_f9_513 = (56);
gea_global_decl_f9_519 = (20);
gea_global_decl_f9_525 = (396);
gea_global_decl_f9_531 = (224);
gea_global_decl_f9_537 = (56);
gea_global_decl_f9_543 = (20);
gea_global_decl_f9_549 = (462);
gea_global_decl_f9_555 = (224);
gea_global_decl_f9_561 = (30);
gea_global_decl_f9_567 = (20);
gea_global_decl_f9_573 = (496);
gea_global_decl_f9_579 = (224);
gea_global_decl_f9_585 = (30);
gea_global_decl_f9_591 = (20);
gea_global_decl_f9_597 = (540);
gea_global_decl_f9_603 = (224);
gea_global_decl_f9_609 = (128);
gea_global_decl_f9_615 = (20);
gea_global_decl_f9_621 = (678);
gea_global_decl_f9_627 = (224);
gea_global_decl_f9_633 = (104);
gea_global_decl_f9_639 = (20);
gea_global_decl_f9_645 = (34);
gea_global_decl_f9_651 = (256);
gea_global_decl_f9_657 = (44.5);
gea_global_decl_f9_663 = (8);
gea_global_decl_f9_669 = (52.5);
gea_global_decl_f9_675 = (98);
gea_global_decl_f9_681 = ((gea::float64Product((16) * (52.5))) - (8));
gea_global_decl_f9_693 = (98);
gea_global_decl_f9_699 = (34);
gea_global_decl_f9_705 = (374);
gea_global_decl_f9_711 = (560);
gea_global_decl_f9_717 = (10);
gea_global_decl_f9_723 = (620);
gea_global_decl_f9_729 = (372);
gea_global_decl_f9_735 = (246);
gea_global_decl_f9_747 = (0);
gea_global_decl_f9_753 = (1);
gea_global_decl_f9_759 = (2);
gea_global_decl_f9_765 = (3);
gea_global_decl_f9_771 = (4);
gea_global_decl_f9_777 = (5);
gea_global_decl_f9_783 = (6);
gea_global_decl_f9_789 = (7);
gea_global_decl_f9_795 = (8);
gea_global_decl_f9_801 = (9);
gea_global_decl_f9_807 = (10);
gea_global_decl_f9_813 = (11);
gea_global_decl_f9_819 = (12);
gea_global_decl_f9_825 = (13);
gea_global_decl_f9_831 = (14);
gea_global_decl_f9_837 = (15);
gea_global_decl_f9_843 = (16);
gea_global_decl_f9_849 = (17);
gea_global_decl_f9_855 = (18);
gea_global_decl_f9_861 = (100);
gea_global_decl_f9_867 = (200);
gea_global_decl_f9_873 = (300);
gea_global_decl_f9_879 = (400);
return;
}
long long gea_body_fn_decl_f9_882(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return (357);
block3:
if (!(((b0)) == 1LL)) goto block6;
return (507);
block6:
if (!(((b0)) == 2LL)) goto block9;
return (657);
block9:
return (807);
}
double gea_body_fn_decl_f9_913(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
return ((34) + (gea::float64Product((b0) * (52.5))));
}
[[maybe_unused]] void gea_body_region_node_f2_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f2_654>()> v5;
gea_global_decl_f2_259 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f2_259_thunk, nullptr});
gea_global_decl_f2_367 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f2_367_thunk, nullptr});
gea_global_decl_f2_419 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f2_419_thunk, nullptr});
gea_global_decl_f2_457 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f2_457_thunk, nullptr});
gea_global_decl_f2_495 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f2_495_thunk, nullptr});
gea_global_decl_f2_64 = (100);
gea_global_decl_f2_70 = (101);
gea_global_decl_f2_76 = (102);
gea_global_decl_f2_82 = (103);
gea_global_decl_f2_88 = (104);
gea_global_decl_f2_94 = (105);
gea_global_decl_f2_112 = (108);
gea_global_decl_f2_118 = (109);
gea_global_decl_f2_124 = (110);
gea_global_decl_f2_130 = (111);
gea_global_decl_f2_142 = (113);
gea_global_decl_f2_154 = (115);
gea_global_decl_f2_160 = (116);
gea_global_decl_f2_166 = (117);
gea_global_decl_f2_172 = (118);
gea_global_decl_f2_178 = (0);
gea_global_decl_f2_184 = (1);
gea_global_decl_f2_190 = (2);
gea_global_decl_f2_196 = (3);
gea_global_decl_f2_202 = (32);
gea_global_decl_f2_208 = (16);
gea_global_decl_f2_214 = (16);
gea_global_decl_f2_220 = (14);
gea_global_decl_f2_226 = (6);
gea_global_decl_f2_232 = (4);
gea_global_decl_f2_238 = (4);
gea_global_decl_f2_244 = (0.94);
gea_global_decl_f2_250 = (0.25);
gea_global_decl_f2_256 = (0.4);
v5 = gea::ConstructorObject<gea::Ref<gea_class_decl_f2_654>()>{&gea_construct_decl_f2_654_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f2_654>()};
gea_global_decl_f2_654 = std::move(v5);
return;
}
std::string gea_body_fn_decl_f2_259(double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
return ("1/1");
block3:
if (!((gea_arg_0) == (1))) goto block6;
return ("1/2");
block6:
if (!((gea_arg_0) == (2))) goto block9;
return ("1/4");
block9:
if (!((gea_arg_0) == (3))) goto block12;
return ("1/8");
block12:
if (!((gea_arg_0) == (4))) goto block15;
return ("1/16");
block15:
if (!((gea_arg_0) == (5))) goto block18;
return ("1/32");
block18:
if (!((gea_arg_0) == (6))) goto block21;
return ("1/64");
block21:
if (!((gea_arg_0) == (7))) goto block24;
return ("1/4T");
block24:
if (!((gea_arg_0) == (8))) goto block27;
return ("1/8T");
block27:
if (!((gea_arg_0) == (9))) goto block30;
return ("1/16T");
block30:
if (!((gea_arg_0) == (10))) goto block33;
return ("1/32T");
block33:
if (!((gea_arg_0) == (11))) goto block36;
return ("1/4D");
block36:
if (!((gea_arg_0) == (12))) goto block39;
return ("1/8D");
block39:
if (!((gea_arg_0) == (13))) goto block42;
return ("1/16D");
block42:
return ("1/16");
}
std::string gea_body_fn_decl_f2_367(double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
return ("A");
block3:
if (!((gea_arg_0) == (1))) goto block6;
return ("B");
block6:
if (!((gea_arg_0) == (2))) goto block9;
return ("AB");
block9:
if (!((gea_arg_0) == (3))) goto block12;
return ("AABB");
block12:
if (!((gea_arg_0) == (4))) goto block15;
return ("AAAB");
block15:
if (!((gea_arg_0) == (5))) goto block18;
return ("ABBA");
block18:
return ("A");
}
std::string gea_body_fn_decl_f2_419(double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
return ("LINEAR");
block3:
if (!((gea_arg_0) == (1))) goto block6;
return ("SMOOTH");
block6:
if (!((gea_arg_0) == (2))) goto block9;
return ("EXP");
block9:
if (!((gea_arg_0) == (3))) goto block12;
return ("OPTICAL");
block12:
return ("SMOOTH");
}
std::string gea_body_fn_decl_f2_457(double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
return ("LINKED");
block3:
if (!((gea_arg_0) == (1))) goto block6;
return ("OFFSET");
block6:
if (!((gea_arg_0) == (2))) goto block9;
return ("INVERSE");
block9:
if (!((gea_arg_0) == (3))) goto block12;
return ("INDEP L/R");
block12:
return ("LINKED");
}
std::string gea_body_fn_decl_f2_495(double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
return ("01. CLASSIC CHOP");
block3:
if (!((gea_arg_0) == (1))) goto block6;
return ("02. EIGHTH PULSE");
block6:
if (!((gea_arg_0) == (2))) goto block9;
return ("03. MORSE CODE");
block9:
if (!((gea_arg_0) == (3))) goto block12;
return ("04. BROKEN FUNK");
block12:
if (!((gea_arg_0) == (4))) goto block15;
return ("05. SPACE ROCK");
block15:
if (!((gea_arg_0) == (5))) goto block18;
return ("06. MOTORIK");
block18:
if (!((gea_arg_0) == (6))) goto block21;
return ("07. TRIPLET RIDE");
block21:
if (!((gea_arg_0) == (7))) goto block24;
return ("08. TAPE STUTTER");
block24:
if (!((gea_arg_0) == (8))) goto block27;
return ("09. SOFT OPTICAL");
block27:
if (!((gea_arg_0) == (9))) goto block30;
return ("10. SHOEGAZE");
block30:
if (!((gea_arg_0) == (10))) goto block33;
return ("11. STEREO RUNNER");
block33:
if (!((gea_arg_0) == (11))) goto block36;
return ("12. PING PONG");
block36:
if (!((gea_arg_0) == (12))) goto block39;
return ("13. EUCLID FIVE");
block39:
if (!((gea_arg_0) == (13))) goto block42;
return ("14. ODD SEVEN");
block42:
if (!((gea_arg_0) == (14))) goto block45;
return ("15. TECHNO GATE");
block45:
if (!((gea_arg_0) == (15))) goto block48;
return ("16. FRACTURED GLASS");
block48:
return ("03. MORSE CODE");
}
long long gea_body_fn_decl_f2_981(const gea::Ref<gea_class_decl_f2_654>& , double gea_arg_0, double gea_arg_1) {
long long v0;
if (!((gea_arg_0) != (0))) goto block2;
v0 = (1);
goto block3;
block2:
v0 = (0);
block3:
{
long long v1;
long long b0;
b0 = v0;
if (!((gea_arg_1) != (0))) goto block5;
v1 = (1);
goto block6;
block5:
v1 = (0);
block6:
{
long long b1;
b1 = v1;
return ((((b0) * (2)) + (b1)) * (32));
}
}
}
double gea_body_fn_decl_f2_2443(const gea::Ref<gea_class_decl_f2_654>& , long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return (1);
block3:
if (!(((b0)) == 1LL)) goto block6;
return (((0.72) - (0.01)) / (0.99));
block6:
if (!(((b0)) == 2LL)) goto block9;
return (1);
block9:
if (!(((b0)) == 3LL)) goto block12;
return (0);
block12:
return (0);
}
[[maybe_unused]] void gea_body_region_node_f1_SourceFile_0_module_body() {

gea_global_decl_f1_37 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f1_37_thunk, nullptr});
gea_global_decl_f1_72 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<int32_t>>, double, double)>{&gea_body_fn_decl_f1_72_thunk, nullptr});
gea_global_decl_f1_129 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)>{&gea_body_fn_decl_f1_129_thunk, nullptr});
gea_global_decl_f1_437 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)>{&gea_body_fn_decl_f1_437_thunk, nullptr});
gea_global_decl_f1_628 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)>{&gea_body_fn_decl_f1_628_thunk, nullptr});
gea_global_decl_f1_798 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)>{&gea_body_fn_decl_f1_798_thunk, nullptr});
gea_global_decl_f1_1042 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)>{&gea_body_fn_decl_f1_1042_thunk, nullptr});
gea_global_decl_f1_1179 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)>{&gea_body_fn_decl_f1_1179_thunk, nullptr});
gea_global_decl_f1_4 = (32);
gea_global_decl_f1_10 = (0.25);
gea_global_decl_f1_16 = (0.4);
gea_global_decl_f1_22 = (1);
gea_global_decl_f1_28 = (0.85);
gea_global_decl_f1_34 = (0.94);
return;
}
[[maybe_unused]] void gea_body_region_node_f8_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f8_357>()> v1;
gea_global_decl_f8_320 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f8_320_thunk, nullptr});
gea_global_decl_f8_297 = (100);
gea_global_decl_f8_302 = (1);
gea_global_decl_f8_307 = (2);
gea_global_decl_f8_312 = (4);
gea_global_decl_f8_317 = (8);
v1 = gea::ConstructorObject<gea::Ref<gea_class_decl_f8_357>()>{&gea_construct_decl_f8_357_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f8_357>()};
gea_global_decl_f8_357 = std::move(v1);
return;
}
long long gea_body_fn_decl_f8_320(double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
return (108);
block3:
if (!((gea_arg_0) == (1))) goto block6;
return (105);
block6:
if (!((gea_arg_0) == (2))) goto block9;
return (111);
block9:
if (!((gea_arg_0) == (3))) goto block12;
return (110);
block12:
return (108);
}
[[maybe_unused]] void gea_body_region_node_f5_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f5_97>()> v0;
gea_global_decl_f5_4 = (1);
gea_global_decl_f5_10 = (2);
gea_global_decl_f5_22 = (4);
gea_global_decl_f5_28 = (5);
gea_global_decl_f5_34 = (6);
gea_global_decl_f5_40 = (7);
gea_global_decl_f5_46 = (8);
gea_global_decl_f5_52 = (9);
gea_global_decl_f5_58 = (10);
gea_global_decl_f5_64 = (11);
gea_global_decl_f5_70 = (0);
gea_global_decl_f5_76 = (1);
gea_global_decl_f5_82 = (2);
gea_global_decl_f5_88 = (1024);
gea_global_decl_f5_94 = (8192);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f5_97>()>{&gea_construct_decl_f5_97_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f5_97>()};
gea_global_decl_f5_97 = std::move(v0);
return;
}
[[maybe_unused]] void gea_body_region_node_f12_SourceFile_0_module_body() {

gea_global_decl_f12_4 = (269687295);
gea_global_decl_f12_10 = (387720447);
gea_global_decl_f12_16 = (320282623);
gea_global_decl_f12_22 = (707936511);
gea_global_decl_f12_28 = (202315007);
gea_global_decl_f12_34 = (573126399);
gea_global_decl_f12_40 = (4025744127);
gea_global_decl_f12_46 = (2594617599);
gea_global_decl_f12_52 = (1685095679);
gea_global_decl_f12_58 = (4120775679);
gea_global_decl_f12_64 = (1547438847);
gea_global_decl_f12_70 = (584314623);
gea_global_decl_f12_76 = (239555839);
gea_global_decl_f12_82 = (886282751);
gea_global_decl_f12_88 = (4097793791);
gea_global_decl_f12_94 = (2810968831);
gea_global_decl_f12_100 = (556283135);
gea_global_decl_f12_106 = (960780287);
gea_global_decl_f12_112 = (674316543);
gea_global_decl_f12_118 = (455159039);
gea_global_decl_f12_124 = (724845823);
gea_global_decl_f12_130 = (723785471);
gea_global_decl_f12_136 = (3648456447);
gea_global_decl_f12_142 = (4120775679);
gea_global_decl_f12_148 = (303439615);
gea_global_decl_f12_154 = (505688319);
gea_global_decl_f12_160 = (951974143);
gea_global_decl_f12_166 = (505754367);
return;
}
[[maybe_unused]] void gea_body_region_node_f4_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f4_175>()> v4;
gea_global_decl_f4_16 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f4_16_thunk, nullptr});
gea_global_decl_f4_40 = (gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f4_40_thunk, nullptr});
gea_global_decl_f4_70 = (gea::CallableObject<bool(double, double, double, double, double, double)>{&gea_body_fn_decl_f4_70_thunk, nullptr});
gea_global_decl_f4_122 = (gea::CallableObject<bool(double, double, double, double, double)>{&gea_body_fn_decl_f4_122_thunk, nullptr});
v4 = gea::ConstructorObject<gea::Ref<gea_class_decl_f4_175>()>{&gea_construct_decl_f4_175_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f4_175>()};
gea_global_decl_f4_175 = std::move(v4);
return;
}
[[maybe_unused]] void gea_body_region_node_f0_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f0_390>()> v1;
gea_global_decl_f0_339 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f0_339_thunk, nullptr});
v1 = gea::ConstructorObject<gea::Ref<gea_class_decl_f0_390>()>{&gea_construct_decl_f0_390_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f0_390>()};
gea_global_decl_f0_390 = std::move(v1);
return;
}
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f2_654>>> gea_body_fn_decl_f10_34(const gea::Ref<gea_class_decl_f10_31>& ) {

return (gea::makeRef<gea::ArrayObject<gea::Ref<gea_class_decl_f2_654>>>());
}
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f5_97>>> gea_body_fn_decl_f10_45(const gea::Ref<gea_class_decl_f10_31>& ) {

return (gea::makeRef<gea::ArrayObject<gea::Ref<gea_class_decl_f5_97>>>());
}
long long gea_body_fn_decl_f2_767(const gea::Ref<gea_class_decl_f2_654>& ) {

return (-(1));
}
long long gea_body_fn_decl_f2_848(const gea::Ref<gea_class_decl_f2_654>& ) {

return (-(1));
}
long long gea_body_fn_decl_f4_178(const gea::Ref<gea_class_decl_f4_175>& ) {

return (1);
}
long long gea_body_fn_decl_f4_183(const gea::Ref<gea_class_decl_f4_175>& ) {

return (1);
}
long long gea_body_fn_decl_f4_188(const gea::Ref<gea_class_decl_f4_175>& ) {

return (0);
}
long long gea_body_fn_decl_f4_193(const gea::Ref<gea_class_decl_f4_175>& ) {

return (0);
}
long long gea_body_fn_decl_f4_198(const gea::Ref<gea_class_decl_f4_175>& ) {

return (900);
}
long long gea_body_fn_decl_f4_203(const gea::Ref<gea_class_decl_f4_175>& ) {

return (420);
}
long long gea_body_fn_decl_f6_58(const gea::Ref<gea_class_decl_f6_55>& ) {

return (0);
}
long long gea_body_fn_decl_f2_657(const gea::Ref<gea_class_decl_f2_654>& ) {

return (1);
}
double gea_body_fn_decl_f2_662(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0.7171717);
}
long long gea_body_fn_decl_f2_667(const gea::Ref<gea_class_decl_f2_654>& ) {

return (1);
}
long long gea_body_fn_decl_f2_672(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_677(const gea::Ref<gea_class_decl_f2_654>& ) {

return (122);
}
long long gea_body_fn_decl_f2_682(const gea::Ref<gea_class_decl_f2_654>& ) {

return (122);
}
long long gea_body_fn_decl_f2_687(const gea::Ref<gea_class_decl_f2_654>& ) {

return (1);
}
long long gea_body_fn_decl_f2_692(const gea::Ref<gea_class_decl_f2_654>& ) {

return (4);
}
long long gea_body_fn_decl_f2_697(const gea::Ref<gea_class_decl_f2_654>& ) {

return (16);
}
long long gea_body_fn_decl_f2_702(const gea::Ref<gea_class_decl_f2_654>& ) {

return (1);
}
long long gea_body_fn_decl_f2_707(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_712(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_717(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_722(const gea::Ref<gea_class_decl_f2_654>& ) {

return (1);
}
long long gea_body_fn_decl_f2_727(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_732(const gea::Ref<gea_class_decl_f2_654>& ) {

return (2);
}
long long gea_body_fn_decl_f2_737(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_742(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_747(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_752(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_757(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_762(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_773(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_778(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_783(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_788(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_854(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_859(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_864(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_869(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_874(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_879(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_884(const gea::Ref<gea_class_decl_f2_654>& ) {

return (0);
}
long long gea_body_fn_decl_f2_905(const gea::Ref<gea_class_decl_f2_654>& ) {

return (1);
}
long long gea_body_fn_decl_f2_910(const gea::Ref<gea_class_decl_f2_654>& ) {

return (1);
}
long long gea_body_fn_decl_f5_100(const gea::Ref<gea_class_decl_f5_97>& ) {

return (1024);
}
long long gea_body_fn_decl_f5_105(const gea::Ref<gea_class_decl_f5_97>& ) {

return (0);
}
long long gea_body_fn_decl_f5_214(const gea::Ref<gea_class_decl_f5_97>& ) {

return (0);
}
}  // namespace
namespace gea::framework::app::generated {
void drainMicrotasks() {
#ifdef GEA_HOST_DECLARED
  ::gea::jsx::detail::drainMicrotasks();
#else
  ::gea::detail::drainPromiseJobs();
#endif
}
}
void __attribute__((weak)) gea_cpp_clear_microtasks() {
#ifdef GEA_HOST_DECLARED
  ::gea::jsx::detail::clearMicrotasks();
#endif
}
extern "C" void __attribute__((weak)) gea_cycle_collection_defer_begin() {
  ++gea::detail::cycleState().deferDepth;
}
extern "C" void __attribute__((weak)) gea_cycle_collection_defer_end() {
  auto& gea_state = gea::detail::cycleState();
  if (gea_state.deferDepth == 0) {
    std::fprintf(stderr, "gea: cycle collection deferral underflow\n");
    std::abort();
  }
  --gea_state.deferDepth;
  try {
    gea::collectCyclesIfNeeded();
  } catch (const std::bad_alloc&) {
    std::fprintf(stderr, "gea: cycle collection deferred after allocation failure\n");
  }
}
void __gea_top_level() {
gea_body_region_node_f4_SourceFile_0_module_body();
gea_body_region_node_f6_SourceFile_0_module_body();
gea_body_region_node_f9_SourceFile_0_module_body();
gea_body_region_node_f2_SourceFile_0_module_body();
gea_body_region_node_f1_SourceFile_0_module_body();
gea_body_region_node_f8_SourceFile_0_module_body();
gea_body_region_node_f5_SourceFile_0_module_body();
gea_body_region_node_f7_SourceFile_0_module_body();
gea_body_region_node_f12_SourceFile_0_module_body();
gea_body_region_node_f0_SourceFile_0_module_body();
gea_body_region_node_f10_SourceFile_0_module_body();
gea::detail::drainPromiseJobs();
}
