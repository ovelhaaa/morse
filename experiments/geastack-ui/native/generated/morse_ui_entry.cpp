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
struct gea_class_decl_f0_388;
struct gea_class_decl_f1_654;
struct gea_class_decl_f3_175;
struct gea_class_decl_f4_97;
struct gea_class_decl_f5_55;
struct gea_class_decl_f7_329;
struct gea_class_decl_f9_31;
struct gea_record_type_391;
}  // namespace
namespace gea::detail {
template <> inline constexpr bool dynamicProtocolOmitted<gea::ArrayObject<gea::Ref<gea_class_decl_f1_654>>> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea::ArrayObject<gea::Ref<gea_class_decl_f4_97>>> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f0_388> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f1_654> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f3_175> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f4_97> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f5_55> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f7_329> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f9_31> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_record_type_391> = true;
}  // namespace gea::detail
namespace {
struct gea_class_decl_f0_388;
struct gea_class_decl_f1_654;
struct gea_class_decl_f3_175;
struct gea_class_decl_f4_97;
struct gea_class_decl_f5_55;
struct gea_class_decl_f7_329;
struct gea_class_decl_f9_31;
struct gea_record_type_391;
struct gea_class_decl_f0_388 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f0_388& value, gea::detail::RefVisitor& visitor)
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
struct gea_class_decl_f1_654 final {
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
  double dragStartValue;
  double hoverTarget;
  double pressedTarget;
  gea::Ref<gea_class_decl_f5_55> events{gea::Ref<gea_class_decl_f5_55>::undefined()};
  gea::Ref<gea_class_decl_f3_175> dirtyRegion{gea::Ref<gea_class_decl_f3_175>::undefined()};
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
  static inline bool gea_present_dragStartValue = true;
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
  static inline gea::NativeIndexAttributes gea_attributes_dragStartValue;
  static inline gea::NativeIndexAttributes gea_attributes_hoverTarget;
  static inline gea::NativeIndexAttributes gea_attributes_pressedTarget;
  static inline gea::NativeIndexAttributes gea_attributes_events;
  static inline gea::NativeIndexAttributes gea_attributes_dirtyRegion;
  static inline gea::NativeIndexAttributes gea_attributes_dirty;
  static inline gea::NativeIndexAttributes gea_attributes_revision;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f1_654& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(depth)>::supported || gea::detail::TraceEdges<decltype(gate)>::supported || gea::detail::TraceEdges<decltype(mix)>::supported || gea::detail::TraceEdges<decltype(swing)>::supported || gea::detail::TraceEdges<decltype(internalBpm)>::supported || gea::detail::TraceEdges<decltype(effectiveBpm)>::supported || gea::detail::TraceEdges<decltype(syncEnabled)>::supported || gea::detail::TraceEdges<decltype(divisionIndex)>::supported || gea::detail::TraceEdges<decltype(activeLength)>::supported || gea::detail::TraceEdges<decltype(shapeId)>::supported || gea::detail::TraceEdges<decltype(stereoMode)>::supported || gea::detail::TraceEdges<decltype(selectedBank)>::supported || gea::detail::TraceEdges<decltype(chainMode)>::supported || gea::detail::TraceEdges<decltype(quantize)>::supported || gea::detail::TraceEdges<decltype(bypass)>::supported || gea::detail::TraceEdges<decltype(presetIndex)>::supported || gea::detail::TraceEdges<decltype(gridPage)>::supported || gea::detail::TraceEdges<decltype(editingChannel)>::supported || gea::detail::TraceEdges<decltype(playheadStep)>::supported || gea::detail::TraceEdges<decltype(stepPhase)>::supported || gea::detail::TraceEdges<decltype(cycleProgress)>::supported || gea::detail::TraceEdges<decltype(playingBank)>::supported || gea::detail::TraceEdges<decltype(pendingBank)>::supported || gea::detail::TraceEdges<decltype(hostSyncActive)>::supported || gea::detail::TraceEdges<decltype(isPlaying)>::supported || gea::detail::TraceEdges<decltype(envL)>::supported || gea::detail::TraceEdges<decltype(envR)>::supported || gea::detail::TraceEdges<decltype(stepEnabled)>::supported || gea::detail::TraceEdges<decltype(stepTie)>::supported || gea::detail::TraceEdges<decltype(stepRatchet)>::supported || gea::detail::TraceEdges<decltype(stepLevel)>::supported || gea::detail::TraceEdges<decltype(stepGateOverride)>::supported || gea::detail::TraceEdges<decltype(activeDragKnob)>::supported || gea::detail::TraceEdges<decltype(dragStartY)>::supported || gea::detail::TraceEdges<decltype(dragStartValue)>::supported || gea::detail::TraceEdges<decltype(hoverTarget)>::supported || gea::detail::TraceEdges<decltype(pressedTarget)>::supported || gea::detail::TraceEdges<decltype(events)>::supported || gea::detail::TraceEdges<decltype(dirtyRegion)>::supported || gea::detail::TraceEdges<decltype(dirty)>::supported || gea::detail::TraceEdges<decltype(revision)>::supported> {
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
    gea::detail::traceRefs(value.dragStartValue, visitor);
    gea::detail::traceRefs(value.hoverTarget, visitor);
    gea::detail::traceRefs(value.pressedTarget, visitor);
    gea::detail::traceRefs(value.events, visitor);
    gea::detail::traceRefs(value.dirtyRegion, visitor);
    gea::detail::traceRefs(value.dirty, visitor);
    gea::detail::traceRefs(value.revision, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_class_decl_f1_654> gea_stringFieldMetadata[] = {
    {"depth", &gea_class_decl_f1_654::gea_present_depth, &gea_class_decl_f1_654::gea_attributes_depth},
    {"gate", &gea_class_decl_f1_654::gea_present_gate, &gea_class_decl_f1_654::gea_attributes_gate},
    {"mix", &gea_class_decl_f1_654::gea_present_mix, &gea_class_decl_f1_654::gea_attributes_mix},
    {"swing", &gea_class_decl_f1_654::gea_present_swing, &gea_class_decl_f1_654::gea_attributes_swing},
    {"internalBpm", &gea_class_decl_f1_654::gea_present_internalBpm, &gea_class_decl_f1_654::gea_attributes_internalBpm},
    {"effectiveBpm", &gea_class_decl_f1_654::gea_present_effectiveBpm, &gea_class_decl_f1_654::gea_attributes_effectiveBpm},
    {"syncEnabled", &gea_class_decl_f1_654::gea_present_syncEnabled, &gea_class_decl_f1_654::gea_attributes_syncEnabled},
    {"divisionIndex", &gea_class_decl_f1_654::gea_present_divisionIndex, &gea_class_decl_f1_654::gea_attributes_divisionIndex},
    {"activeLength", &gea_class_decl_f1_654::gea_present_activeLength, &gea_class_decl_f1_654::gea_attributes_activeLength},
    {"shapeId", &gea_class_decl_f1_654::gea_present_shapeId, &gea_class_decl_f1_654::gea_attributes_shapeId},
    {"stereoMode", &gea_class_decl_f1_654::gea_present_stereoMode, &gea_class_decl_f1_654::gea_attributes_stereoMode},
    {"selectedBank", &gea_class_decl_f1_654::gea_present_selectedBank, &gea_class_decl_f1_654::gea_attributes_selectedBank},
    {"chainMode", &gea_class_decl_f1_654::gea_present_chainMode, &gea_class_decl_f1_654::gea_attributes_chainMode},
    {"quantize", &gea_class_decl_f1_654::gea_present_quantize, &gea_class_decl_f1_654::gea_attributes_quantize},
    {"bypass", &gea_class_decl_f1_654::gea_present_bypass, &gea_class_decl_f1_654::gea_attributes_bypass},
    {"presetIndex", &gea_class_decl_f1_654::gea_present_presetIndex, &gea_class_decl_f1_654::gea_attributes_presetIndex},
    {"gridPage", &gea_class_decl_f1_654::gea_present_gridPage, &gea_class_decl_f1_654::gea_attributes_gridPage},
    {"editingChannel", &gea_class_decl_f1_654::gea_present_editingChannel, &gea_class_decl_f1_654::gea_attributes_editingChannel},
    {"playheadStep", &gea_class_decl_f1_654::gea_present_playheadStep, &gea_class_decl_f1_654::gea_attributes_playheadStep},
    {"stepPhase", &gea_class_decl_f1_654::gea_present_stepPhase, &gea_class_decl_f1_654::gea_attributes_stepPhase},
    {"cycleProgress", &gea_class_decl_f1_654::gea_present_cycleProgress, &gea_class_decl_f1_654::gea_attributes_cycleProgress},
    {"playingBank", &gea_class_decl_f1_654::gea_present_playingBank, &gea_class_decl_f1_654::gea_attributes_playingBank},
    {"pendingBank", &gea_class_decl_f1_654::gea_present_pendingBank, &gea_class_decl_f1_654::gea_attributes_pendingBank},
    {"hostSyncActive", &gea_class_decl_f1_654::gea_present_hostSyncActive, &gea_class_decl_f1_654::gea_attributes_hostSyncActive},
    {"isPlaying", &gea_class_decl_f1_654::gea_present_isPlaying, &gea_class_decl_f1_654::gea_attributes_isPlaying},
    {"envL", &gea_class_decl_f1_654::gea_present_envL, &gea_class_decl_f1_654::gea_attributes_envL},
    {"envR", &gea_class_decl_f1_654::gea_present_envR, &gea_class_decl_f1_654::gea_attributes_envR},
    {"stepEnabled", &gea_class_decl_f1_654::gea_present_stepEnabled, &gea_class_decl_f1_654::gea_attributes_stepEnabled},
    {"stepTie", &gea_class_decl_f1_654::gea_present_stepTie, &gea_class_decl_f1_654::gea_attributes_stepTie},
    {"stepRatchet", &gea_class_decl_f1_654::gea_present_stepRatchet, &gea_class_decl_f1_654::gea_attributes_stepRatchet},
    {"stepLevel", &gea_class_decl_f1_654::gea_present_stepLevel, &gea_class_decl_f1_654::gea_attributes_stepLevel},
    {"stepGateOverride", &gea_class_decl_f1_654::gea_present_stepGateOverride, &gea_class_decl_f1_654::gea_attributes_stepGateOverride},
    {"activeDragKnob", &gea_class_decl_f1_654::gea_present_activeDragKnob, &gea_class_decl_f1_654::gea_attributes_activeDragKnob},
    {"dragStartY", &gea_class_decl_f1_654::gea_present_dragStartY, &gea_class_decl_f1_654::gea_attributes_dragStartY},
    {"dragStartValue", &gea_class_decl_f1_654::gea_present_dragStartValue, &gea_class_decl_f1_654::gea_attributes_dragStartValue},
    {"hoverTarget", &gea_class_decl_f1_654::gea_present_hoverTarget, &gea_class_decl_f1_654::gea_attributes_hoverTarget},
    {"pressedTarget", &gea_class_decl_f1_654::gea_present_pressedTarget, &gea_class_decl_f1_654::gea_attributes_pressedTarget},
    {"events", &gea_class_decl_f1_654::gea_present_events, &gea_class_decl_f1_654::gea_attributes_events},
    {"dirtyRegion", &gea_class_decl_f1_654::gea_present_dirtyRegion, &gea_class_decl_f1_654::gea_attributes_dirtyRegion},
    {"dirty", &gea_class_decl_f1_654::gea_present_dirty, &gea_class_decl_f1_654::gea_attributes_dirty},
    {"revision", &gea_class_decl_f1_654::gea_present_revision, &gea_class_decl_f1_654::gea_attributes_revision},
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
      || visit("dragStartValue", self.gea_present_dragStartValue, self.gea_attributes_dragStartValue)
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
struct gea_class_decl_f3_175 final {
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
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f3_175& value, gea::detail::RefVisitor& visitor)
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
struct gea_class_decl_f4_97 final {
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
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f4_97& value, gea::detail::RefVisitor& visitor)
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
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_class_decl_f4_97> gea_stringFieldMetadata[] = {
    {"capacity", &gea_class_decl_f4_97::gea_present_capacity, &gea_class_decl_f4_97::gea_attributes_capacity},
    {"count", &gea_class_decl_f4_97::gea_present_count, &gea_class_decl_f4_97::gea_attributes_count},
    {"opcodes", &gea_class_decl_f4_97::gea_present_opcodes, &gea_class_decl_f4_97::gea_attributes_opcodes},
    {"x", &gea_class_decl_f4_97::gea_present_x, &gea_class_decl_f4_97::gea_attributes_x},
    {"y", &gea_class_decl_f4_97::gea_present_y, &gea_class_decl_f4_97::gea_attributes_y},
    {"w", &gea_class_decl_f4_97::gea_present_w, &gea_class_decl_f4_97::gea_attributes_w},
    {"h", &gea_class_decl_f4_97::gea_present_h, &gea_class_decl_f4_97::gea_attributes_h},
    {"p0", &gea_class_decl_f4_97::gea_present_p0, &gea_class_decl_f4_97::gea_attributes_p0},
    {"p1", &gea_class_decl_f4_97::gea_present_p1, &gea_class_decl_f4_97::gea_attributes_p1},
    {"p2", &gea_class_decl_f4_97::gea_present_p2, &gea_class_decl_f4_97::gea_attributes_p2},
    {"color", &gea_class_decl_f4_97::gea_present_color, &gea_class_decl_f4_97::gea_attributes_color},
    {"color2", &gea_class_decl_f4_97::gea_present_color2, &gea_class_decl_f4_97::gea_attributes_color2},
    {"textOffset", &gea_class_decl_f4_97::gea_present_textOffset, &gea_class_decl_f4_97::gea_attributes_textOffset},
    {"textLength", &gea_class_decl_f4_97::gea_present_textLength, &gea_class_decl_f4_97::gea_attributes_textLength},
    {"textArena", &gea_class_decl_f4_97::gea_present_textArena, &gea_class_decl_f4_97::gea_attributes_textArena},
    {"textArenaUsed", &gea_class_decl_f4_97::gea_present_textArenaUsed, &gea_class_decl_f4_97::gea_attributes_textArenaUsed},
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
struct gea_class_decl_f5_55 final {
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
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f5_55& value, gea::detail::RefVisitor& visitor)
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
struct gea_class_decl_f7_329 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f7_329& value, gea::detail::RefVisitor& visitor)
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
struct gea_class_decl_f9_31 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f1_654>>> states;
  gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f4_97>>> buffers;
  gea::Ref<gea_class_decl_f7_329> controller{gea::Ref<gea_class_decl_f7_329>::undefined()};
  gea::Ref<gea_class_decl_f0_388> renderer{gea::Ref<gea_class_decl_f0_388>::undefined()};
  static inline bool gea_present_states = true;
  static inline bool gea_present_buffers = true;
  static inline bool gea_present_controller = true;
  static inline bool gea_present_renderer = true;
  static inline gea::NativeIndexAttributes gea_attributes_states;
  static inline gea::NativeIndexAttributes gea_attributes_buffers;
  static inline gea::NativeIndexAttributes gea_attributes_controller;
  static inline gea::NativeIndexAttributes gea_attributes_renderer;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f9_31& value, gea::detail::RefVisitor& visitor)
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
    if (gea_present_states) gea_declared.push_back(gea::PropertyKey::string("states"));
    if (gea_present_buffers) gea_declared.push_back(gea::PropertyKey::string("buffers"));
    if (gea_present_controller) gea_declared.push_back(gea::PropertyKey::string("controller"));
    if (gea_present_renderer) gea_declared.push_back(gea::PropertyKey::string("renderer"));
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
  }
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    if (gea_present_states && gea_attributes_states.enumerable) gea_out.push_back("states");
    if (gea_present_buffers && gea_attributes_buffers.enumerable) gea_out.push_back("buffers");
    if (gea_present_controller && gea_attributes_controller.enumerable) gea_out.push_back("controller");
    if (gea_present_renderer && gea_attributes_renderer.enumerable) gea_out.push_back("renderer");
    return true;
  }
};
struct gea_record_type_391 final {
  gea::CallableObject<double()> morse_ui_create;
  gea::CallableObject<double(double)> morse_ui_destroy;
  gea::CallableObject<double(double, double, double, double)> morse_ui_pointer_down;
  gea::CallableObject<double(double, double, double)> morse_ui_pointer_move;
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
  [[maybe_unused]] friend auto geaTraceRefs(const gea_record_type_391& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(morse_ui_create)>::supported || gea::detail::TraceEdges<decltype(morse_ui_destroy)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_down)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_move)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_up)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_cancel)>::supported || gea::detail::TraceEdges<decltype(morse_ui_wheel)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_host_param)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_knob)>::supported || gea::detail::TraceEdges<decltype(morse_ui_sync_step)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_playhead)>::supported || gea::detail::TraceEdges<decltype(morse_ui_update_telemetry)>::supported || gea::detail::TraceEdges<decltype(morse_ui_render)>::supported || gea::detail::TraceEdges<decltype(morse_ui_is_dirty)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_is_full)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_x)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_y)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_w)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_h)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_count)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_type)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_id_a)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_id_b)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_id_c)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_val_a)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_val_b)>::supported || gea::detail::TraceEdges<decltype(morse_ui_events_clear)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_count)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_opcode)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_x)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_y)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_w)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_h)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_p0)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_p1)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_color)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_color2)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_text_offset)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_text_length)>::supported || gea::detail::TraceEdges<decltype(morse_ui_text_arena_used)>::supported || gea::detail::TraceEdges<decltype(morse_ui_text_arena_char)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_knob)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_bank)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_chain)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_division)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_length)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_bypass)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_preset)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_mode)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_tie)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_staccato)>::supported> {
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
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_record_type_391> gea_stringFieldMetadata[] = {
    {"morse_ui_create", &gea_record_type_391::gea_present_morse_ui_create, &gea_record_type_391::gea_attributes_morse_ui_create},
    {"morse_ui_destroy", &gea_record_type_391::gea_present_morse_ui_destroy, &gea_record_type_391::gea_attributes_morse_ui_destroy},
    {"morse_ui_pointer_down", &gea_record_type_391::gea_present_morse_ui_pointer_down, &gea_record_type_391::gea_attributes_morse_ui_pointer_down},
    {"morse_ui_pointer_move", &gea_record_type_391::gea_present_morse_ui_pointer_move, &gea_record_type_391::gea_attributes_morse_ui_pointer_move},
    {"morse_ui_pointer_up", &gea_record_type_391::gea_present_morse_ui_pointer_up, &gea_record_type_391::gea_attributes_morse_ui_pointer_up},
    {"morse_ui_pointer_cancel", &gea_record_type_391::gea_present_morse_ui_pointer_cancel, &gea_record_type_391::gea_attributes_morse_ui_pointer_cancel},
    {"morse_ui_wheel", &gea_record_type_391::gea_present_morse_ui_wheel, &gea_record_type_391::gea_attributes_morse_ui_wheel},
    {"morse_ui_set_host_param", &gea_record_type_391::gea_present_morse_ui_set_host_param, &gea_record_type_391::gea_attributes_morse_ui_set_host_param},
    {"morse_ui_set_knob", &gea_record_type_391::gea_present_morse_ui_set_knob, &gea_record_type_391::gea_attributes_morse_ui_set_knob},
    {"morse_ui_sync_step", &gea_record_type_391::gea_present_morse_ui_sync_step, &gea_record_type_391::gea_attributes_morse_ui_sync_step},
    {"morse_ui_set_playhead", &gea_record_type_391::gea_present_morse_ui_set_playhead, &gea_record_type_391::gea_attributes_morse_ui_set_playhead},
    {"morse_ui_update_telemetry", &gea_record_type_391::gea_present_morse_ui_update_telemetry, &gea_record_type_391::gea_attributes_morse_ui_update_telemetry},
    {"morse_ui_render", &gea_record_type_391::gea_present_morse_ui_render, &gea_record_type_391::gea_attributes_morse_ui_render},
    {"morse_ui_is_dirty", &gea_record_type_391::gea_present_morse_ui_is_dirty, &gea_record_type_391::gea_attributes_morse_ui_is_dirty},
    {"morse_ui_dirty_is_full", &gea_record_type_391::gea_present_morse_ui_dirty_is_full, &gea_record_type_391::gea_attributes_morse_ui_dirty_is_full},
    {"morse_ui_dirty_x", &gea_record_type_391::gea_present_morse_ui_dirty_x, &gea_record_type_391::gea_attributes_morse_ui_dirty_x},
    {"morse_ui_dirty_y", &gea_record_type_391::gea_present_morse_ui_dirty_y, &gea_record_type_391::gea_attributes_morse_ui_dirty_y},
    {"morse_ui_dirty_w", &gea_record_type_391::gea_present_morse_ui_dirty_w, &gea_record_type_391::gea_attributes_morse_ui_dirty_w},
    {"morse_ui_dirty_h", &gea_record_type_391::gea_present_morse_ui_dirty_h, &gea_record_type_391::gea_attributes_morse_ui_dirty_h},
    {"morse_ui_event_count", &gea_record_type_391::gea_present_morse_ui_event_count, &gea_record_type_391::gea_attributes_morse_ui_event_count},
    {"morse_ui_event_type", &gea_record_type_391::gea_present_morse_ui_event_type, &gea_record_type_391::gea_attributes_morse_ui_event_type},
    {"morse_ui_event_id_a", &gea_record_type_391::gea_present_morse_ui_event_id_a, &gea_record_type_391::gea_attributes_morse_ui_event_id_a},
    {"morse_ui_event_id_b", &gea_record_type_391::gea_present_morse_ui_event_id_b, &gea_record_type_391::gea_attributes_morse_ui_event_id_b},
    {"morse_ui_event_id_c", &gea_record_type_391::gea_present_morse_ui_event_id_c, &gea_record_type_391::gea_attributes_morse_ui_event_id_c},
    {"morse_ui_event_val_a", &gea_record_type_391::gea_present_morse_ui_event_val_a, &gea_record_type_391::gea_attributes_morse_ui_event_val_a},
    {"morse_ui_event_val_b", &gea_record_type_391::gea_present_morse_ui_event_val_b, &gea_record_type_391::gea_attributes_morse_ui_event_val_b},
    {"morse_ui_events_clear", &gea_record_type_391::gea_present_morse_ui_events_clear, &gea_record_type_391::gea_attributes_morse_ui_events_clear},
    {"morse_ui_cmd_count", &gea_record_type_391::gea_present_morse_ui_cmd_count, &gea_record_type_391::gea_attributes_morse_ui_cmd_count},
    {"morse_ui_cmd_opcode", &gea_record_type_391::gea_present_morse_ui_cmd_opcode, &gea_record_type_391::gea_attributes_morse_ui_cmd_opcode},
    {"morse_ui_cmd_x", &gea_record_type_391::gea_present_morse_ui_cmd_x, &gea_record_type_391::gea_attributes_morse_ui_cmd_x},
    {"morse_ui_cmd_y", &gea_record_type_391::gea_present_morse_ui_cmd_y, &gea_record_type_391::gea_attributes_morse_ui_cmd_y},
    {"morse_ui_cmd_w", &gea_record_type_391::gea_present_morse_ui_cmd_w, &gea_record_type_391::gea_attributes_morse_ui_cmd_w},
    {"morse_ui_cmd_h", &gea_record_type_391::gea_present_morse_ui_cmd_h, &gea_record_type_391::gea_attributes_morse_ui_cmd_h},
    {"morse_ui_cmd_p0", &gea_record_type_391::gea_present_morse_ui_cmd_p0, &gea_record_type_391::gea_attributes_morse_ui_cmd_p0},
    {"morse_ui_cmd_p1", &gea_record_type_391::gea_present_morse_ui_cmd_p1, &gea_record_type_391::gea_attributes_morse_ui_cmd_p1},
    {"morse_ui_cmd_color", &gea_record_type_391::gea_present_morse_ui_cmd_color, &gea_record_type_391::gea_attributes_morse_ui_cmd_color},
    {"morse_ui_cmd_color2", &gea_record_type_391::gea_present_morse_ui_cmd_color2, &gea_record_type_391::gea_attributes_morse_ui_cmd_color2},
    {"morse_ui_cmd_text_offset", &gea_record_type_391::gea_present_morse_ui_cmd_text_offset, &gea_record_type_391::gea_attributes_morse_ui_cmd_text_offset},
    {"morse_ui_cmd_text_length", &gea_record_type_391::gea_present_morse_ui_cmd_text_length, &gea_record_type_391::gea_attributes_morse_ui_cmd_text_length},
    {"morse_ui_text_arena_used", &gea_record_type_391::gea_present_morse_ui_text_arena_used, &gea_record_type_391::gea_attributes_morse_ui_text_arena_used},
    {"morse_ui_text_arena_char", &gea_record_type_391::gea_present_morse_ui_text_arena_char, &gea_record_type_391::gea_attributes_morse_ui_text_arena_char},
    {"morse_ui_get_knob", &gea_record_type_391::gea_present_morse_ui_get_knob, &gea_record_type_391::gea_attributes_morse_ui_get_knob},
    {"morse_ui_get_bank", &gea_record_type_391::gea_present_morse_ui_get_bank, &gea_record_type_391::gea_attributes_morse_ui_get_bank},
    {"morse_ui_get_chain", &gea_record_type_391::gea_present_morse_ui_get_chain, &gea_record_type_391::gea_attributes_morse_ui_get_chain},
    {"morse_ui_get_division", &gea_record_type_391::gea_present_morse_ui_get_division, &gea_record_type_391::gea_attributes_morse_ui_get_division},
    {"morse_ui_get_length", &gea_record_type_391::gea_present_morse_ui_get_length, &gea_record_type_391::gea_attributes_morse_ui_get_length},
    {"morse_ui_get_bypass", &gea_record_type_391::gea_present_morse_ui_get_bypass, &gea_record_type_391::gea_attributes_morse_ui_get_bypass},
    {"morse_ui_get_preset", &gea_record_type_391::gea_present_morse_ui_get_preset, &gea_record_type_391::gea_attributes_morse_ui_get_preset},
    {"morse_ui_get_step_mode", &gea_record_type_391::gea_present_morse_ui_get_step_mode, &gea_record_type_391::gea_attributes_morse_ui_get_step_mode},
    {"morse_ui_get_step_tie", &gea_record_type_391::gea_present_morse_ui_get_step_tie, &gea_record_type_391::gea_attributes_morse_ui_get_step_tie},
    {"morse_ui_get_step_staccato", &gea_record_type_391::gea_present_morse_ui_get_step_staccato, &gea_record_type_391::gea_attributes_morse_ui_get_step_staccato},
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
      || visit("morse_ui_get_step_staccato", self.gea_present_morse_ui_get_step_staccato, self.gea_attributes_morse_ui_get_step_staccato);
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
gea::CallableObject<std::string(double)> gea_global_decl_f0_337;
gea::ConstructorObject<gea::Ref<gea_class_decl_f0_388>()> gea_global_decl_f0_388;
long long gea_global_decl_f1_112;
long long gea_global_decl_f1_118;
long long gea_global_decl_f1_124;
long long gea_global_decl_f1_130;
long long gea_global_decl_f1_142;
long long gea_global_decl_f1_154;
long long gea_global_decl_f1_160;
long long gea_global_decl_f1_166;
long long gea_global_decl_f1_172;
long long gea_global_decl_f1_178;
long long gea_global_decl_f1_184;
long long gea_global_decl_f1_190;
long long gea_global_decl_f1_196;
long long gea_global_decl_f1_202;
long long gea_global_decl_f1_208;
long long gea_global_decl_f1_214;
long long gea_global_decl_f1_220;
long long gea_global_decl_f1_226;
long long gea_global_decl_f1_232;
long long gea_global_decl_f1_238;
double gea_global_decl_f1_244;
double gea_global_decl_f1_250;
double gea_global_decl_f1_256;
gea::CallableObject<std::string(double)> gea_global_decl_f1_259;
gea::CallableObject<std::string(double)> gea_global_decl_f1_367;
gea::CallableObject<std::string(double)> gea_global_decl_f1_419;
gea::CallableObject<std::string(double)> gea_global_decl_f1_457;
gea::CallableObject<std::string(double)> gea_global_decl_f1_495;
long long gea_global_decl_f1_64;
gea::ConstructorObject<gea::Ref<gea_class_decl_f1_654>()> gea_global_decl_f1_654;
long long gea_global_decl_f1_70;
long long gea_global_decl_f1_76;
long long gea_global_decl_f1_82;
long long gea_global_decl_f1_88;
long long gea_global_decl_f1_94;
long long gea_global_decl_f11_10;
long long gea_global_decl_f11_100;
long long gea_global_decl_f11_106;
long long gea_global_decl_f11_112;
long long gea_global_decl_f11_118;
long long gea_global_decl_f11_124;
long long gea_global_decl_f11_130;
long long gea_global_decl_f11_136;
long long gea_global_decl_f11_142;
long long gea_global_decl_f11_148;
long long gea_global_decl_f11_154;
long long gea_global_decl_f11_16;
long long gea_global_decl_f11_160;
long long gea_global_decl_f11_166;
long long gea_global_decl_f11_22;
long long gea_global_decl_f11_28;
long long gea_global_decl_f11_34;
long long gea_global_decl_f11_4;
long long gea_global_decl_f11_40;
long long gea_global_decl_f11_46;
long long gea_global_decl_f11_52;
long long gea_global_decl_f11_58;
long long gea_global_decl_f11_64;
long long gea_global_decl_f11_70;
long long gea_global_decl_f11_76;
long long gea_global_decl_f11_82;
long long gea_global_decl_f11_88;
long long gea_global_decl_f11_94;
gea::CallableObject<bool(double, double, double, double, double)> gea_global_decl_f3_122;
gea::CallableObject<double(double)> gea_global_decl_f3_16;
gea::ConstructorObject<gea::Ref<gea_class_decl_f3_175>()> gea_global_decl_f3_175;
gea::CallableObject<double(double, double, double)> gea_global_decl_f3_40;
gea::CallableObject<bool(double, double, double, double, double, double)> gea_global_decl_f3_70;
long long gea_global_decl_f4_10;
long long gea_global_decl_f4_22;
long long gea_global_decl_f4_28;
long long gea_global_decl_f4_34;
long long gea_global_decl_f4_4;
long long gea_global_decl_f4_40;
long long gea_global_decl_f4_46;
long long gea_global_decl_f4_52;
long long gea_global_decl_f4_58;
long long gea_global_decl_f4_64;
long long gea_global_decl_f4_70;
long long gea_global_decl_f4_76;
long long gea_global_decl_f4_82;
long long gea_global_decl_f4_88;
long long gea_global_decl_f4_94;
gea::ConstructorObject<gea::Ref<gea_class_decl_f4_97>()> gea_global_decl_f4_97;
long long gea_global_decl_f5_10;
long long gea_global_decl_f5_16;
long long gea_global_decl_f5_22;
long long gea_global_decl_f5_28;
long long gea_global_decl_f5_34;
long long gea_global_decl_f5_40;
long long gea_global_decl_f5_46;
long long gea_global_decl_f5_52;
gea::ConstructorObject<gea::Ref<gea_class_decl_f5_55>()> gea_global_decl_f5_55;
double gea_global_decl_f6_12;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_97>, double, double, double, double, std::string, std::string, double, double, double, double, double, double, bool)> gea_global_decl_f6_182;
double gea_global_decl_f6_23;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_97>, double, double, double, double, double, double, double)> gea_global_decl_f6_31;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_97>, double, double, double, double, std::string, double, double, double, gea::Optional<double>, gea::Optional<double>, gea::Optional<double>)> gea_global_decl_f6_84;
long long gea_global_decl_f7_289;
gea::CallableObject<double(double)> gea_global_decl_f7_292;
gea::ConstructorObject<gea::Ref<gea_class_decl_f7_329>()> gea_global_decl_f7_329;
long long gea_global_decl_f8_105;
long long gea_global_decl_f8_111;
long long gea_global_decl_f8_117;
long long gea_global_decl_f8_123;
long long gea_global_decl_f8_129;
long long gea_global_decl_f8_135;
long long gea_global_decl_f8_141;
long long gea_global_decl_f8_147;
long long gea_global_decl_f8_15;
long long gea_global_decl_f8_153;
long long gea_global_decl_f8_159;
long long gea_global_decl_f8_165;
long long gea_global_decl_f8_171;
long long gea_global_decl_f8_177;
long long gea_global_decl_f8_183;
long long gea_global_decl_f8_189;
long long gea_global_decl_f8_195;
long long gea_global_decl_f8_201;
long long gea_global_decl_f8_207;
long long gea_global_decl_f8_213;
long long gea_global_decl_f8_219;
long long gea_global_decl_f8_225;
long long gea_global_decl_f8_231;
long long gea_global_decl_f8_237;
long long gea_global_decl_f8_243;
long long gea_global_decl_f8_249;
long long gea_global_decl_f8_255;
long long gea_global_decl_f8_261;
long long gea_global_decl_f8_267;
long long gea_global_decl_f8_273;
long long gea_global_decl_f8_279;
long long gea_global_decl_f8_285;
long long gea_global_decl_f8_291;
long long gea_global_decl_f8_297;
long long gea_global_decl_f8_303;
long long gea_global_decl_f8_309;
long long gea_global_decl_f8_315;
long long gea_global_decl_f8_321;
long long gea_global_decl_f8_327;
long long gea_global_decl_f8_333;
long long gea_global_decl_f8_339;
long long gea_global_decl_f8_345;
long long gea_global_decl_f8_351;
long long gea_global_decl_f8_357;
long long gea_global_decl_f8_363;
long long gea_global_decl_f8_369;
long long gea_global_decl_f8_375;
long long gea_global_decl_f8_381;
long long gea_global_decl_f8_387;
long long gea_global_decl_f8_393;
long long gea_global_decl_f8_399;
long long gea_global_decl_f8_405;
long long gea_global_decl_f8_411;
long long gea_global_decl_f8_417;
long long gea_global_decl_f8_423;
long long gea_global_decl_f8_429;
long long gea_global_decl_f8_435;
long long gea_global_decl_f8_441;
long long gea_global_decl_f8_447;
long long gea_global_decl_f8_45;
long long gea_global_decl_f8_453;
long long gea_global_decl_f8_459;
long long gea_global_decl_f8_465;
long long gea_global_decl_f8_471;
long long gea_global_decl_f8_477;
long long gea_global_decl_f8_483;
long long gea_global_decl_f8_489;
long long gea_global_decl_f8_495;
long long gea_global_decl_f8_501;
long long gea_global_decl_f8_507;
long long gea_global_decl_f8_51;
long long gea_global_decl_f8_513;
long long gea_global_decl_f8_519;
long long gea_global_decl_f8_525;
long long gea_global_decl_f8_531;
long long gea_global_decl_f8_537;
long long gea_global_decl_f8_543;
long long gea_global_decl_f8_549;
long long gea_global_decl_f8_555;
long long gea_global_decl_f8_561;
long long gea_global_decl_f8_567;
long long gea_global_decl_f8_57;
long long gea_global_decl_f8_573;
long long gea_global_decl_f8_579;
long long gea_global_decl_f8_585;
long long gea_global_decl_f8_591;
long long gea_global_decl_f8_597;
long long gea_global_decl_f8_603;
long long gea_global_decl_f8_609;
long long gea_global_decl_f8_615;
long long gea_global_decl_f8_621;
long long gea_global_decl_f8_627;
long long gea_global_decl_f8_63;
long long gea_global_decl_f8_633;
long long gea_global_decl_f8_639;
long long gea_global_decl_f8_645;
long long gea_global_decl_f8_651;
double gea_global_decl_f8_657;
long long gea_global_decl_f8_663;
double gea_global_decl_f8_669;
long long gea_global_decl_f8_675;
double gea_global_decl_f8_681;
long long gea_global_decl_f8_69;
long long gea_global_decl_f8_693;
long long gea_global_decl_f8_699;
long long gea_global_decl_f8_705;
long long gea_global_decl_f8_711;
long long gea_global_decl_f8_717;
long long gea_global_decl_f8_723;
long long gea_global_decl_f8_729;
long long gea_global_decl_f8_735;
long long gea_global_decl_f8_747;
long long gea_global_decl_f8_75;
long long gea_global_decl_f8_753;
long long gea_global_decl_f8_759;
long long gea_global_decl_f8_765;
long long gea_global_decl_f8_771;
long long gea_global_decl_f8_777;
long long gea_global_decl_f8_783;
long long gea_global_decl_f8_789;
long long gea_global_decl_f8_795;
long long gea_global_decl_f8_801;
long long gea_global_decl_f8_807;
long long gea_global_decl_f8_81;
long long gea_global_decl_f8_813;
long long gea_global_decl_f8_819;
long long gea_global_decl_f8_825;
long long gea_global_decl_f8_831;
long long gea_global_decl_f8_837;
long long gea_global_decl_f8_843;
long long gea_global_decl_f8_849;
long long gea_global_decl_f8_855;
long long gea_global_decl_f8_861;
long long gea_global_decl_f8_867;
long long gea_global_decl_f8_87;
long long gea_global_decl_f8_873;
long long gea_global_decl_f8_879;
gea::CallableObject<double(double)> gea_global_decl_f8_882;
long long gea_global_decl_f8_9;
gea::CallableObject<double(double)> gea_global_decl_f8_913;
long long gea_global_decl_f8_93;
long long gea_global_decl_f8_99;
gea::Ref<gea_class_decl_f9_31> gea_global_decl_f9_2546;
gea::Ref<gea_record_type_391> gea_global_decl_f9_2553;
long long gea_global_decl_f9_28;
gea::ConstructorObject<gea::Ref<gea_class_decl_f9_31>()> gea_global_decl_f9_31;
gea::Ref<gea::TypedArray<uint8_t>> gea_global_decl_f9_3429;
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_63(const gea::Ref<gea_class_decl_f5_55>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_71(const gea::Ref<gea_class_decl_f5_55>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_79(const gea::Ref<gea_class_decl_f5_55>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_87(const gea::Ref<gea_class_decl_f5_55>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_95(const gea::Ref<gea_class_decl_f5_55>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_103(const gea::Ref<gea_class_decl_f5_55>& gea_this);
void gea_body_fn_decl_f5_235(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f5_254(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f5_276(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f5_295(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f5_317(const gea::Ref<gea_class_decl_f5_55>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7);
void gea_body_fn_decl_f5_409(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f5_436(const gea::Ref<gea_class_decl_f5_55>& gea_this, double gea_arg_0, double gea_arg_1);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f1_793(const gea::Ref<gea_class_decl_f1_654>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f1_804(const gea::Ref<gea_class_decl_f1_654>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f1_815(const gea::Ref<gea_class_decl_f1_654>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f1_826(const gea::Ref<gea_class_decl_f1_654>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f1_837(const gea::Ref<gea_class_decl_f1_654>& gea_this);
gea::Ref<gea_class_decl_f5_55> gea_body_fn_decl_f1_874(const gea::Ref<gea_class_decl_f1_654>& gea_this);
gea::Ref<gea_class_decl_f3_175> gea_body_fn_decl_f1_882(const gea::Ref<gea_class_decl_f1_654>& gea_this);
void gea_body_fn_decl_f1_900(const gea::Ref<gea_class_decl_f1_654>& gea_this);
void gea_body_fn_decl_f1_928(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0);
void gea_body_fn_decl_f1_1021(const gea::Ref<gea_class_decl_f1_654>& gea_this);
void gea_body_fn_decl_f1_1398(const gea::Ref<gea_class_decl_f1_654>& gea_this);
void gea_body_fn_decl_f1_1426(const gea::Ref<gea_class_decl_f1_654>& gea_this);
void gea_body_fn_decl_f1_1459(const gea::Ref<gea_class_decl_f1_654>& gea_this);
void gea_body_fn_decl_f1_1489(const gea::Ref<gea_class_decl_f1_654>& gea_this);
void gea_body_fn_decl_f1_1519(const gea::Ref<gea_class_decl_f1_654>& gea_this);
void gea_body_fn_decl_f1_1549(const gea::Ref<gea_class_decl_f1_654>& gea_this);
void gea_body_fn_decl_f1_1610(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0);
void gea_body_fn_decl_f1_1715(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7);
long long gea_body_fn_decl_f1_1964(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
long long gea_body_fn_decl_f1_2003(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
long long gea_body_fn_decl_f1_2042(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
double gea_body_fn_decl_f1_2081(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
double gea_body_fn_decl_f1_2120(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
long long gea_body_fn_decl_f1_2160(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0);
long long gea_body_fn_decl_f1_2212(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0);
long long gea_body_fn_decl_f1_2233(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f1_2342(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f1_2497(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f1_2578(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f1_3182(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9);
long long gea_body_fn_decl_f7_332(const gea::Ref<gea_class_decl_f7_329>& gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f1_654> gea_arg_2);
long long gea_body_fn_decl_f7_332_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, double gea_arg_0, double gea_arg_1, const gea::Ref<gea_class_decl_f1_654>& gea_arg_2);
void gea_body_fn_decl_f7_716(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f7_716_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f7_832(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f7_832_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f7_2326(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f7_2326_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f7_2593(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0);
void gea_body_fn_decl_f7_2593_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0);
void gea_body_fn_decl_f7_2675(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0);
void gea_body_fn_decl_f7_2675_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0);
void gea_body_fn_decl_f7_2710(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
void gea_body_fn_decl_f7_2710_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f4_110(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_118(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_126(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_134(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_142(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_150(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_158(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_166(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f4_174(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f4_182(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f4_190(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f4_198(const gea::Ref<gea_class_decl_f4_97>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f4_206(const gea::Ref<gea_class_decl_f4_97>& gea_this);
void gea_body_fn_decl_f4_418(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2);
void gea_body_fn_decl_f4_449(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4);
void gea_body_fn_decl_f4_526(const gea::Ref<gea_class_decl_f4_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5);
void gea_body_fn_decl_f4_566(const gea::Ref<gea_class_decl_f4_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, long long gea_arg_6);
void gea_body_fn_decl_f4_609(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3);
void gea_body_fn_decl_f4_643(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4);
void gea_body_fn_decl_f4_680(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f4_723(const gea::Ref<gea_class_decl_f4_97>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5);
void gea_body_fn_decl_f4_763(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f4_830(const gea::Ref<gea_class_decl_f4_97>& gea_this, std::string gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, long long gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f4_830_stable_borrow(const gea::Ref<gea_class_decl_f4_97>& gea_this, const std::string& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, long long gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f6_31(gea::Ref<gea_class_decl_f4_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f6_31_stable_borrow(const gea::Ref<gea_class_decl_f4_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f6_84(gea::Ref<gea_class_decl_f4_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11);
void gea_body_fn_decl_f6_84_stable_borrow(const gea::Ref<gea_class_decl_f4_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11);
void gea_body_fn_decl_f6_182(gea::Ref<gea_class_decl_f4_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, double gea_arg_7, long long gea_arg_8, long long gea_arg_9, long long gea_arg_10, long long gea_arg_11, long long gea_arg_12, bool gea_arg_13);
void gea_body_fn_decl_f6_182_stable_borrow(const gea::Ref<gea_class_decl_f4_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, const std::string& gea_arg_5, const std::string& gea_arg_6, double gea_arg_7, long long gea_arg_8, long long gea_arg_9, long long gea_arg_10, long long gea_arg_11, long long gea_arg_12, bool gea_arg_13);
std::string gea_body_fn_decl_f0_337(double gea_arg_0);
void gea_body_fn_decl_f0_391(const gea::Ref<gea_class_decl_f0_388>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, gea::Ref<gea_class_decl_f4_97> gea_arg_1);
void gea_body_fn_decl_f0_391_stable_borrow(const gea::Ref<gea_class_decl_f0_388>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, const gea::Ref<gea_class_decl_f4_97>& gea_arg_1);
gea::Ref<gea_class_decl_f7_329> gea_body_fn_decl_f9_56(const gea::Ref<gea_class_decl_f9_31>& gea_this);
gea::Ref<gea_class_decl_f0_388> gea_body_fn_decl_f9_63(const gea::Ref<gea_class_decl_f9_31>& gea_this);
void gea_body_fn_decl_f9_70(const gea::Ref<gea_class_decl_f9_31>& gea_this);
long long gea_body_fn_decl_f9_178(const gea::Ref<gea_class_decl_f9_31>& gea_this);
double gea_body_fn_decl_f9_279(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f9_330(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f9_374(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_410(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_446(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
long long gea_body_fn_decl_f9_494(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f9_536(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f9_578(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8);
long long gea_body_fn_decl_f9_659(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_750(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10);
double gea_body_fn_decl_f9_836(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_888(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_917(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_948(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_979(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_1010(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_1042(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_1074(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_1105(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_1164(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_1223(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_1282(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_1341(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_1400(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_1459(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_1492(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_1521(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_1577(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_1633(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_1689(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_1745(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_1801(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_1857(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_1913(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_1969(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_2025(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_2081(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_2137(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_2166(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_2222(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_2259(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_2288(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_2317(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_2346(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_2375(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f9_2404(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_2433(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_2470(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f9_2507(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1);
[[maybe_unused]] void gea_body_region_node_f9_SourceFile_0_module_body();
double gea_body_fn_decl_f9_2558();
double gea_body_fn_decl_f9_2567(double gea_arg_0);
double gea_body_fn_decl_f9_2580(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f9_2605(double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f9_2626(double gea_arg_0);
double gea_body_fn_decl_f9_2639(double gea_arg_0);
double gea_body_fn_decl_f9_2652(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f9_2677(double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f9_2698(double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f9_2719(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8);
double gea_body_fn_decl_f9_2764(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_2781(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10);
double gea_body_fn_decl_f9_2834(double gea_arg_0);
double gea_body_fn_decl_f9_2847(double gea_arg_0);
double gea_body_fn_decl_f9_2860(double gea_arg_0);
double gea_body_fn_decl_f9_2873(double gea_arg_0);
double gea_body_fn_decl_f9_2886(double gea_arg_0);
double gea_body_fn_decl_f9_2899(double gea_arg_0);
double gea_body_fn_decl_f9_2912(double gea_arg_0);
double gea_body_fn_decl_f9_2925(double gea_arg_0);
double gea_body_fn_decl_f9_2938(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_2955(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_2972(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_2989(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3006(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3023(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3040(double gea_arg_0);
double gea_body_fn_decl_f9_3053(double gea_arg_0);
double gea_body_fn_decl_f9_3066(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3083(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3100(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3117(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3134(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3151(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3168(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3185(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3202(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3219(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3236(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3253(double gea_arg_0);
double gea_body_fn_decl_f9_3266(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3283(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3300(double gea_arg_0);
double gea_body_fn_decl_f9_3313(double gea_arg_0);
double gea_body_fn_decl_f9_3326(double gea_arg_0);
double gea_body_fn_decl_f9_3339(double gea_arg_0);
double gea_body_fn_decl_f9_3352(double gea_arg_0);
double gea_body_fn_decl_f9_3365(double gea_arg_0);
double gea_body_fn_decl_f9_3378(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3395(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f9_3412(double gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f3_208(const gea::Ref<gea_class_decl_f3_175>& gea_this, long long gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f3_261(const gea::Ref<gea_class_decl_f3_175>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3);
void gea_body_fn_decl_f3_427(const gea::Ref<gea_class_decl_f3_175>& gea_this);
double gea_body_fn_decl_f3_474(const gea::Ref<gea_class_decl_f3_175>& gea_this);
long long gea_body_fn_decl_f3_498(const gea::Ref<gea_class_decl_f3_175>& gea_this);
void gea_body_fn_decl_f5_111(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5);
void gea_body_fn_decl_f5_223(const gea::Ref<gea_class_decl_f5_55>& gea_this);
double gea_body_fn_decl_f1_907(const gea::Ref<gea_class_decl_f1_654>& gea_this);
double gea_body_fn_decl_f1_1601(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_1679(const gea::Ref<gea_class_decl_f1_654>& gea_this);
double gea_body_fn_decl_f1_1696(const gea::Ref<gea_class_decl_f1_654>& gea_this);
double gea_body_fn_decl_f1_2296(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0);
void gea_body_fn_decl_f4_219(const gea::Ref<gea_class_decl_f4_97>& gea_this);
void gea_body_fn_decl_f4_238(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, long long gea_arg_7, double gea_arg_8, long long gea_arg_9, double gea_arg_10, long long gea_arg_11);
[[maybe_unused]] void gea_body_region_node_f6_SourceFile_0_module_body();
gea::Ref<gea_class_decl_f1_654> gea_body_fn_decl_f9_100(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
gea::Ref<gea_class_decl_f4_97> gea_body_fn_decl_f9_139(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f9_230(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f3_16(double gea_arg_0);
double gea_body_fn_decl_f3_40(double gea_arg_0, double gea_arg_1, long long gea_arg_2);
bool gea_body_fn_decl_f3_70(double gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5);
bool gea_body_fn_decl_f3_122(double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4);
[[maybe_unused]] void gea_body_region_node_f5_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f8_SourceFile_0_module_body();
long long gea_body_fn_decl_f8_882(long long gea_arg_0);
double gea_body_fn_decl_f8_913(long long gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f1_SourceFile_0_module_body();
std::string gea_body_fn_decl_f1_259(double gea_arg_0);
std::string gea_body_fn_decl_f1_367(double gea_arg_0);
std::string gea_body_fn_decl_f1_419(double gea_arg_0);
std::string gea_body_fn_decl_f1_457(double gea_arg_0);
std::string gea_body_fn_decl_f1_495(double gea_arg_0);
long long gea_body_fn_decl_f1_966(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2);
[[maybe_unused]] void gea_body_region_node_f7_SourceFile_0_module_body();
long long gea_body_fn_decl_f7_292(double gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f4_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f11_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f3_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f0_SourceFile_0_module_body();
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f1_654>>> gea_body_fn_decl_f9_34(const gea::Ref<gea_class_decl_f9_31>& gea_this);
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f4_97>>> gea_body_fn_decl_f9_45(const gea::Ref<gea_class_decl_f9_31>& gea_this);
long long gea_body_fn_decl_f1_767(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_848(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f3_178(const gea::Ref<gea_class_decl_f3_175>& gea_this);
long long gea_body_fn_decl_f3_183(const gea::Ref<gea_class_decl_f3_175>& gea_this);
long long gea_body_fn_decl_f3_188(const gea::Ref<gea_class_decl_f3_175>& gea_this);
long long gea_body_fn_decl_f3_193(const gea::Ref<gea_class_decl_f3_175>& gea_this);
long long gea_body_fn_decl_f3_198(const gea::Ref<gea_class_decl_f3_175>& gea_this);
long long gea_body_fn_decl_f3_203(const gea::Ref<gea_class_decl_f3_175>& gea_this);
long long gea_body_fn_decl_f5_58(const gea::Ref<gea_class_decl_f5_55>& gea_this);
long long gea_body_fn_decl_f1_657(const gea::Ref<gea_class_decl_f1_654>& gea_this);
double gea_body_fn_decl_f1_662(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_667(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_672(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_677(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_682(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_687(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_692(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_697(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_702(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_707(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_712(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_717(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_722(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_727(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_732(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_737(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_742(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_747(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_752(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_757(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_762(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_773(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_778(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_783(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_788(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_854(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_859(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_864(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_869(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_890(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f1_895(const gea::Ref<gea_class_decl_f1_654>& gea_this);
long long gea_body_fn_decl_f4_100(const gea::Ref<gea_class_decl_f4_97>& gea_this);
long long gea_body_fn_decl_f4_105(const gea::Ref<gea_class_decl_f4_97>& gea_this);
long long gea_body_fn_decl_f4_214(const gea::Ref<gea_class_decl_f4_97>& gea_this);
bool gea_class_decl_f1_654::gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
}
bool gea_class_decl_f1_654::gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
}
void gea_class_decl_f1_654::gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
}
void gea_class_decl_f1_654::gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
}
bool gea_class_decl_f1_654::gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
}
bool gea_class_decl_f1_654::gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
}
void gea_class_decl_f1_654::gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    gea::detail::appendNativeStringFieldKeys(*this, gea_stringFieldMetadata, gea_declared);
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
}
bool gea_class_decl_f1_654::gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    gea::detail::appendNativeEnumerableStringFieldKeys(*this, gea_stringFieldMetadata, gea_out);
    return true;
}
inline constexpr char gea_decl_tag_fn_decl_f5_63 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_71 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_79 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_87 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_95 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_103 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_235 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_254 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_276 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_295 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_317 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_409 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_436 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_793 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_804 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_815 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_826 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_837 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_874 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_882 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_900 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_928 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1021 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1398 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1426 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1459 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1489 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1519 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1549 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1610 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1715 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1964 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2003 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2042 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2081 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2120 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2160 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2212 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2233 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2342 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2497 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2578 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_3182 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_332 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_716 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_832 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_2326 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_2593 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_2675 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_2710 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_110 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_118 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_126 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_134 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_142 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_150 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_158 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_166 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_174 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_182 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_190 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_198 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_206 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_418 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_449 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_526 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_566 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_609 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_643 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_680 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_723 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_763 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_830 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_31 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_84 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_182 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_337 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_391 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_56 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_63 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_70 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_178 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_279 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_330 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_374 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_410 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_446 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_494 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_536 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_578 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_659 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_750 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_836 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_888 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_917 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_948 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_979 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1010 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1042 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1074 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1105 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1164 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1223 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1282 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1341 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1400 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1459 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1492 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1521 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1577 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1633 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1689 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1745 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1801 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1857 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1913 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_1969 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2025 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2081 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2137 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2166 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2222 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2259 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2288 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2317 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2346 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2375 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2404 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2433 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2470 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2507 = 0;
inline constexpr char gea_decl_tag_region_node_f9_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2558 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2567 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2580 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2605 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2626 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2639 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2652 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2677 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2698 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2719 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2764 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2781 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2834 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2847 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2860 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2873 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2886 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2899 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2912 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2925 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2938 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2955 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2972 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_2989 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3006 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3023 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3040 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3053 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3066 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3083 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3100 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3117 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3134 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3151 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3168 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3185 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3202 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3219 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3236 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3253 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3266 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3283 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3300 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3313 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3326 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3339 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3352 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3365 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3378 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3395 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_3412 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_208 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_261 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_427 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_474 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_498 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_111 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_223 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_907 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1601 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1679 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1696 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_2296 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_219 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_238 = 0;
inline constexpr char gea_decl_tag_region_node_f6_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_100 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_139 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_230 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_16 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_40 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_70 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_122 = 0;
inline constexpr char gea_decl_tag_region_node_f5_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f8_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_882 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_913 = 0;
inline constexpr char gea_decl_tag_region_node_f1_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_259 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_367 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_419 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_457 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_495 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_966 = 0;
inline constexpr char gea_decl_tag_region_node_f7_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_292 = 0;
inline constexpr char gea_decl_tag_region_node_f4_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f11_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f3_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f0_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_34 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_45 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_767 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_848 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_178 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_183 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_188 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_193 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_198 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_203 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_58 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_657 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_662 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_667 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_672 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_677 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_682 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_687 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_692 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_697 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_702 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_707 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_712 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_717 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_722 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_727 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_732 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_737 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_742 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_747 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_752 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_757 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_762 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_773 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_778 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_783 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_788 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_854 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_859 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_864 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_869 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_890 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_895 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_100 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_105 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_214 = 0;
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_63_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this) { return gea_body_fn_decl_f5_63(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_71_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this) { return gea_body_fn_decl_f5_71(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_79_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this) { return gea_body_fn_decl_f5_79(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_87_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this) { return gea_body_fn_decl_f5_87(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_95_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this) { return gea_body_fn_decl_f5_95(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_103_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this) { return gea_body_fn_decl_f5_103(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f5_235_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this, double gea_arg_0) { gea_body_fn_decl_f5_235(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_254_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f5_254(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_276_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this, double gea_arg_0) { gea_body_fn_decl_f5_276(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_295_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f5_295(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_317_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f5_317(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_409_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this, double gea_arg_0) { gea_body_fn_decl_f5_409(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_436_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f5_436(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f1_793_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_793(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f1_804_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_804(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f1_815_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_815(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f1_826_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_826(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f1_837_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_837(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f5_55> gea_body_fn_decl_f1_874_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_874(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f3_175> gea_body_fn_decl_f1_882_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_882(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_900_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { gea_body_fn_decl_f1_900(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_928_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0) { gea_body_fn_decl_f1_928(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1021_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { gea_body_fn_decl_f1_1021(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1398_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { gea_body_fn_decl_f1_1398(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1426_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { gea_body_fn_decl_f1_1426(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1459_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { gea_body_fn_decl_f1_1459(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1489_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { gea_body_fn_decl_f1_1489(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1519_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { gea_body_fn_decl_f1_1519(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1549_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { gea_body_fn_decl_f1_1549(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1610_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0) { gea_body_fn_decl_f1_1610(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1715_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f1_1715(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_1964_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f1_1964(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f1_2003_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f1_2003(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f1_2042_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f1_2042(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f1_2081_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f1_2081(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_2120_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f1_2120(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_2160_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f1_2160(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f1_2212_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f1_2212(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f1_2233_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f1_2233(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static void gea_body_fn_decl_f1_2342_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f1_2342(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_2497_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0) { return gea_body_fn_decl_f1_2497(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f1_2578_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f1_2578(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f1_3182_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9) { gea_body_fn_decl_f1_3182(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f7_332_thunk(void*, gea::Ref<gea_class_decl_f7_329> gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f1_654> gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f7_332_stable_borrow(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_716_thunk(void*, gea::Ref<gea_class_decl_f7_329> gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f7_716_stable_borrow(gea_this, gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_832_thunk(void*, gea::Ref<gea_class_decl_f7_329> gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) { gea_body_fn_decl_f7_832_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<gea::Optional<double>>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_2326_thunk(void*, gea::Ref<gea_class_decl_f7_329> gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f7_2326_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_2593_thunk(void*, gea::Ref<gea_class_decl_f7_329> gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0) { gea_body_fn_decl_f7_2593_stable_borrow(gea_this, gea_arg_0); }
[[maybe_unused]] static void gea_body_fn_decl_f7_2675_thunk(void*, gea::Ref<gea_class_decl_f7_329> gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0) { gea_body_fn_decl_f7_2675_stable_borrow(gea_this, gea_arg_0); }
[[maybe_unused]] static void gea_body_fn_decl_f7_2710_thunk(void*, gea::Ref<gea_class_decl_f7_329> gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f7_2710_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f4_110_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_110(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_118_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_118(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_126_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_126(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_134_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_134(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_142_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_142(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_150_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_150(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_158_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_158(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_166_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_166(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f4_174_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_174(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f4_182_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_182(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f4_190_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_190(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f4_198_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_198(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f4_206_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return gea_body_fn_decl_f4_206(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f4_418_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f4_418(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_449_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f4_449(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_526_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f4_526(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_566_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f4_566(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_609_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f4_609(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_643_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f4_643(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_680_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f4_680(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_723_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f4_723(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_763_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f4_763(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_830_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, std::string gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6) { gea_body_fn_decl_f4_830_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), static_cast<long long>(gea_arg_4), std::forward<gea::Optional<double>>(gea_arg_5), std::forward<gea::Optional<double>>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_31_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f6_31_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_84_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, std::string gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11) { gea_body_fn_decl_f6_84_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), gea_arg_5, static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7), static_cast<long long>(gea_arg_8), std::forward<gea::Optional<double>>(gea_arg_9), std::forward<gea::Optional<double>>(gea_arg_10), std::forward<gea::Optional<double>>(gea_arg_11)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_182_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, bool gea_arg_13) { gea_body_fn_decl_f6_182_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), gea_arg_5, gea_arg_6, std::forward<double>(gea_arg_7), static_cast<long long>(gea_arg_8), static_cast<long long>(gea_arg_9), static_cast<long long>(gea_arg_10), static_cast<long long>(gea_arg_11), static_cast<long long>(gea_arg_12), std::forward<bool>(gea_arg_13)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f0_337_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f0_337(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f0_391_thunk(void*, gea::Ref<gea_class_decl_f0_388> gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, gea::Ref<gea_class_decl_f4_97> gea_arg_1) { gea_body_fn_decl_f0_391_stable_borrow(gea_this, gea_arg_0, gea_arg_1); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f7_329> gea_body_fn_decl_f9_56_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this) { return gea_body_fn_decl_f9_56(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f0_388> gea_body_fn_decl_f9_63_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this) { return gea_body_fn_decl_f9_63(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f9_70_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this) { gea_body_fn_decl_f9_70(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f9_178_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this) { return static_cast<double>(gea_body_fn_decl_f9_178(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_279_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f9_279(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_330_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f9_330(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_374_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_374(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_410_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_410(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_446_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f9_446(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_494_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f9_494(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_536_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f9_536(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_578_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) { return static_cast<double>(gea_body_fn_decl_f9_578(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_659_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_659(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_750_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) { return static_cast<double>(gea_body_fn_decl_f9_750(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9), std::forward<double>(gea_arg_10))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_836_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_836(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_888_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_888(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_917_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f9_917(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_948_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f9_948(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_979_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f9_979(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1010_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_1010(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1042_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f9_1042(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1074_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f9_1074(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1105_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_1105(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1164_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_1164(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1223_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_1223(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1282_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_1282(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1341_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_1341(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1400_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_1400(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1459_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f9_1459(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1492_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_1492(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1521_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_1521(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1577_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_1577(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1633_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_1633(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1689_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_1689(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1745_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_1745(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1801_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_1801(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1857_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_1857(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1913_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_1913(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_1969_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_1969(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2025_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_2025(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2081_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_2081(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2137_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_2137(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2166_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_2166(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2222_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_2222(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2259_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_2259(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2288_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_2288(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2317_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_2317(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2346_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_2346(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2375_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_2375(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2404_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_2404(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2433_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_2433(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2470_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_2470(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2507_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f9_2507(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2558_thunk(void*) { return gea_body_fn_decl_f9_2558(); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2567_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2567(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2580_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f9_2580(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2605_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f9_2605(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2626_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2626(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2639_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2639(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2652_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f9_2652(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2677_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f9_2677(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2698_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f9_2698(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2719_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) { return gea_body_fn_decl_f9_2719(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2764_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_2764(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2781_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) { return gea_body_fn_decl_f9_2781(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9), std::forward<double>(gea_arg_10)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2834_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2834(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2847_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2847(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2860_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2860(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2873_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2873(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2886_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2886(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2899_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2899(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2912_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2912(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2925_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_2925(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2938_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_2938(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2955_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_2955(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2972_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_2972(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_2989_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_2989(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3006_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3006(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3023_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3023(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3040_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_3040(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3053_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_3053(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3066_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3066(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3083_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3083(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3100_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3100(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3117_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3117(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3134_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3134(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3151_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3151(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3168_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3168(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3185_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3185(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3202_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3202(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3219_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3219(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3236_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3236(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3253_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_3253(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3266_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3266(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3283_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3283(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3300_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_3300(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3313_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_3313(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3326_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_3326(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3339_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_3339(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3352_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_3352(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3365_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f9_3365(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3378_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3378(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3395_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3395(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_3412_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f9_3412(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_208_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f3_208(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_261_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f3_261(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_427_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this) { gea_body_fn_decl_f3_427(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_474_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this) { return gea_body_fn_decl_f3_474(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_498_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_498(gea_this)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_111_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f5_111(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_223_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this) { gea_body_fn_decl_f5_223(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_907_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_907(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_1601_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_1601(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_1679_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_1679(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_1696_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_1696(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_2296_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0) { return gea_body_fn_decl_f1_2296(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_219_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { gea_body_fn_decl_f4_219(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f4_238_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11) { gea_body_fn_decl_f4_238(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7), std::forward<double>(gea_arg_8), static_cast<long long>(gea_arg_9), std::forward<double>(gea_arg_10), static_cast<long long>(gea_arg_11)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f1_654> gea_body_fn_decl_f9_100_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_100(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f4_97> gea_body_fn_decl_f9_139_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return gea_body_fn_decl_f9_139(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f9_230_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f9_230(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f3_16_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_16(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_40_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f3_40(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static bool gea_body_fn_decl_f3_70_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { return gea_body_fn_decl_f3_70(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static bool gea_body_fn_decl_f3_122_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { return gea_body_fn_decl_f3_122(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static double gea_body_fn_decl_f8_882_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f8_882(static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f8_913_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f8_913(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f1_259_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f1_259(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f1_367_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f1_367(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f1_419_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f1_419(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f1_457_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f1_457(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f1_495_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f1_495(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_966_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f1_966(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f7_292_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f7_292(std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f1_654>>> gea_body_fn_decl_f9_34_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this) { return gea_body_fn_decl_f9_34(gea_this); }
[[maybe_unused]] static gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f4_97>>> gea_body_fn_decl_f9_45_thunk(void*, gea::Ref<gea_class_decl_f9_31> gea_this) { return gea_body_fn_decl_f9_45(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_767_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_767(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_848_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_848(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_178_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_178(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_183_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_183(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_188_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_188(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_193_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_193(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_198_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_198(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_203_thunk(void*, gea::Ref<gea_class_decl_f3_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_203(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f5_58_thunk(void*, gea::Ref<gea_class_decl_f5_55> gea_this) { return static_cast<double>(gea_body_fn_decl_f5_58(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_657_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_657(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_662_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return gea_body_fn_decl_f1_662(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_667_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_667(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_672_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_672(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_677_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_677(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_682_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_682(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_687_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_687(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_692_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_692(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_697_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_697(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_702_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_702(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_707_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_707(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_712_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_712(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_717_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_717(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_722_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_722(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_727_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_727(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_732_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_732(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_737_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_737(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_742_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_742(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_747_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_747(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_752_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_752(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_757_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_757(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_762_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_762(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_773_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_773(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_778_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_778(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_783_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_783(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_788_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_788(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_854_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_854(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_859_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_859(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_864_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_864(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_869_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_869(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_890_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_890(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_895_thunk(void*, gea::Ref<gea_class_decl_f1_654> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_895(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_100_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_100(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_105_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_105(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_214_thunk(void*, gea::Ref<gea_class_decl_f4_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f4_214(gea_this)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f0_388> gea_construct_decl_f0_388(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f0_388::gea_method_state.get() != gea_method_state) gea_class_decl_f0_388::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f0_388> gea_this = gea::makeRef<gea_class_decl_f0_388>();
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f0_388> gea_construct_decl_f0_388_thunk(void* gea_environment) { return gea_construct_decl_f0_388(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f1_654> gea_construct_decl_f1_654(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f1_654::gea_method_state.get() != gea_method_state) gea_class_decl_f1_654::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f1_654> gea_this = gea::makeRef<gea_class_decl_f1_654>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_657(gea_this); gea_this->depth = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_662(gea_this); gea_this->gate = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_667(gea_this); gea_this->mix = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_677(gea_this); gea_this->internalBpm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_682(gea_this); gea_this->effectiveBpm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_687(gea_this); gea_this->syncEnabled = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_692(gea_this); gea_this->divisionIndex = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_697(gea_this); gea_this->activeLength = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_702(gea_this); gea_this->shapeId = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_722(gea_this); gea_this->quantize = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_732(gea_this); gea_this->presetIndex = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_767(gea_this); gea_this->pendingBank = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_793(gea_this); gea_this->stepEnabled = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_804(gea_this); gea_this->stepTie = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_815(gea_this); gea_this->stepRatchet = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_826(gea_this); gea_this->stepLevel = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_837(gea_this); gea_this->stepGateOverride = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_848(gea_this); gea_this->activeDragKnob = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_864(gea_this); gea_this->hoverTarget = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_869(gea_this); gea_this->pressedTarget = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_874(gea_this); gea_this->events = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_882(gea_this); gea_this->dirtyRegion = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_890(gea_this); gea_this->dirty = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_895(gea_this); gea_this->revision = gea_field_initializer_value; }
gea_body_fn_decl_f1_900(gea_this);
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f1_654> gea_construct_decl_f1_654_thunk(void* gea_environment) { return gea_construct_decl_f1_654(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f3_175> gea_construct_decl_f3_175(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f3_175::gea_method_state.get() != gea_method_state) gea_class_decl_f3_175::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f3_175> gea_this = gea::makeRef<gea_class_decl_f3_175>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_178(gea_this); gea_this->hasDirty = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_183(gea_this); gea_this->isFull = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_198(gea_this); gea_this->x1 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_203(gea_this); gea_this->y1 = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f3_175> gea_construct_decl_f3_175_thunk(void* gea_environment) { return gea_construct_decl_f3_175(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f4_97> gea_construct_decl_f4_97(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f4_97::gea_method_state.get() != gea_method_state) gea_class_decl_f4_97::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f4_97> gea_this = gea::makeRef<gea_class_decl_f4_97>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_100(gea_this); gea_this->capacity = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_110(gea_this); gea_this->opcodes = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_118(gea_this); gea_this->x = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_126(gea_this); gea_this->y = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_134(gea_this); gea_this->w = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_142(gea_this); gea_this->h = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_150(gea_this); gea_this->p0 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_158(gea_this); gea_this->p1 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_166(gea_this); gea_this->p2 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_174(gea_this); gea_this->color = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_182(gea_this); gea_this->color2 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_190(gea_this); gea_this->textOffset = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_198(gea_this); gea_this->textLength = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f4_206(gea_this); gea_this->textArena = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f4_97> gea_construct_decl_f4_97_thunk(void* gea_environment) { return gea_construct_decl_f4_97(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f5_55> gea_construct_decl_f5_55(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f5_55::gea_method_state.get() != gea_method_state) gea_class_decl_f5_55::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f5_55> gea_this = gea::makeRef<gea_class_decl_f5_55>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_63(gea_this); gea_this->types = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_71(gea_this); gea_this->idA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_79(gea_this); gea_this->idB = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_87(gea_this); gea_this->idC = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_95(gea_this); gea_this->valA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_103(gea_this); gea_this->valB = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f5_55> gea_construct_decl_f5_55_thunk(void* gea_environment) { return gea_construct_decl_f5_55(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f7_329> gea_construct_decl_f7_329(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f7_329::gea_method_state.get() != gea_method_state) gea_class_decl_f7_329::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f7_329> gea_this = gea::makeRef<gea_class_decl_f7_329>();
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f7_329> gea_construct_decl_f7_329_thunk(void* gea_environment) { return gea_construct_decl_f7_329(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f9_31> gea_construct_decl_f9_31(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f9_31::gea_method_state.get() != gea_method_state) gea_class_decl_f9_31::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f9_31> gea_this = gea::makeRef<gea_class_decl_f9_31>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f9_34(gea_this); gea_this->states = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f9_45(gea_this); gea_this->buffers = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f9_56(gea_this); gea_this->controller = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f9_63(gea_this); gea_this->renderer = gea_field_initializer_value; }
gea_body_fn_decl_f9_70(gea_this);
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f9_31> gea_construct_decl_f9_31_thunk(void* gea_environment) { return gea_construct_decl_f9_31(static_cast<gea::NativeClassMethodState*>(gea_environment)); }

gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_63(const gea::Ref<gea_class_decl_f5_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_71(const gea::Ref<gea_class_decl_f5_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_79(const gea::Ref<gea_class_decl_f5_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_87(const gea::Ref<gea_class_decl_f5_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_95(const gea::Ref<gea_class_decl_f5_55>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_103(const gea::Ref<gea_class_decl_f5_55>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
void gea_body_fn_decl_f5_235(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_111(gea_this, (1), (b0), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_254(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0, double gea_arg_1) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_111(gea_this, (2), (b0), (0), (0), (gea_arg_1), (0));
return;
}
void gea_body_fn_decl_f5_276(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_111(gea_this, (3), (b0), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_295(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0, double gea_arg_1) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_111(gea_this, (4), (b0), (0), (0), (gea_arg_1), (0));
return;
}
void gea_body_fn_decl_f5_317(const gea::Ref<gea_class_decl_f5_55>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7) {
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
gea_body_fn_decl_f5_111(gea_this, (5), (gea_arg_0), (gea_arg_1), (b4), (gea_arg_6), (gea_arg_7));
return;
}
}
}
void gea_body_fn_decl_f5_409(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0) {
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
gea_body_fn_decl_f5_111(gea_this, (6), v1, (0), (0), v0, (0));
return;
}
void gea_body_fn_decl_f5_436(const gea::Ref<gea_class_decl_f5_55>& gea_this, double gea_arg_0, double gea_arg_1) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_111(gea_this, (7), (gea_arg_0), (0), (0), (gea_arg_1), (0));
return;
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f1_793(const gea::Ref<gea_class_decl_f1_654>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f1_804(const gea::Ref<gea_class_decl_f1_654>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f1_815(const gea::Ref<gea_class_decl_f1_654>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f1_826(const gea::Ref<gea_class_decl_f1_654>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f1_837(const gea::Ref<gea_class_decl_f1_654>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (4))))));
}
gea::Ref<gea_class_decl_f5_55> gea_body_fn_decl_f1_874(const gea::Ref<gea_class_decl_f1_654>& ) {

return (gea_global_decl_f5_55.construct());
}
gea::Ref<gea_class_decl_f3_175> gea_body_fn_decl_f1_882(const gea::Ref<gea_class_decl_f1_654>& ) {

return (gea_global_decl_f3_175.construct());
}
void gea_body_fn_decl_f1_900(const gea::Ref<gea_class_decl_f1_654>& gea_this) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1021(gea_this);
return;
}
void gea_body_fn_decl_f1_928(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0) {
double b0;
b0 = (gea_body_fn_decl_f3_40((gea_arg_0), (30), (300)));
gea_this->internalBpm = (b0);
if (!((gea_this->hostSyncActive) == (0))) goto block3;
gea_this->effectiveBpm = (b0);
block3:
return;
}
void gea_body_fn_decl_f1_1021(const gea::Ref<gea_class_decl_f1_654>& gea_this) {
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
gea_body_fn_decl_f1_1715(gea_this, (0), (0), (b0), (b9), (b11), (1), (b8), (b7));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1715(gea_this, (0), (1), (b0), (b9), (b11), (1), (b8), (b7));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1715(gea_this, (1), (0), (b0), (b3), (b5), (1), (b2), (b1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1715(gea_this, (1), (1), (b0), (b3), (b5), (1), (b2), (b1));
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
gea_body_fn_decl_f1_1398(gea_this);
return;
}
void gea_body_fn_decl_f1_1398(const gea::Ref<gea_class_decl_f1_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_208(gea_this->dirtyRegion, (900), (420));
return;
}
void gea_body_fn_decl_f1_1426(const gea::Ref<gea_class_decl_f1_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_261(gea_this->dirtyRegion, (0), (0), (900), (static_cast<long long>((54)) + (2)));
return;
}
void gea_body_fn_decl_f1_1459(const gea::Ref<gea_class_decl_f1_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_261(gea_this->dirtyRegion, (20), (66), (248), (140));
return;
}
void gea_body_fn_decl_f1_1489(const gea::Ref<gea_class_decl_f1_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_261(gea_this->dirtyRegion, (282), (66), (598), (140));
return;
}
void gea_body_fn_decl_f1_1519(const gea::Ref<gea_class_decl_f1_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_261(gea_this->dirtyRegion, (20), (218), (860), (186));
return;
}
void gea_body_fn_decl_f1_1549(const gea::Ref<gea_class_decl_f1_654>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_261(gea_this->dirtyRegion, (static_cast<long long>((34)) - (10)), (static_cast<long long>((256)) - (10)), (static_cast<double>((832)) + (20)), (static_cast<long long>((98)) + (26)));
return;
}
void gea_body_fn_decl_f1_1610(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0) {
double v2;
double b0;
v2 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_0)));
b0 = (gea_body_fn_decl_f3_40(v2, (1), (32)));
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
gea_body_fn_decl_f1_1459(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_this);
return;
}
void gea_body_fn_decl_f1_1715(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_2;
b1 = gea_arg_3;
b2 = gea_arg_5;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
{
long long v1;
long long b3;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f1_966(gea_this, (gea_arg_0), (gea_arg_1), (b0)));
if (!(((b1)) != 0LL)) goto block8;
v1 = (1);
goto block9;
block8:
v1 = (0);
block9:
{
long long v3;
long long b4;
b4 = v1;
if (!(((b4)) != 0LL)) goto block14;
{
bool v2;
v2 = ((gea_arg_4) != (0));
if (!(v2)) goto block14;
v3 = (1);
goto block15;
}
block14:
v3 = (0);
block15:
{
long long v4;
long long b5;
b5 = v3;
if (!(((b2)) < 1LL)) goto block17;
v4 = (1);
goto block18;
block17:
{
long long v5;
if (!(((b2)) > 4LL)) goto block20;
v5 = (4);
goto block21;
block20:
v5 = (gea::integerBitwiseOr((b2), (0)));
block21:
v4 = v5;
}
block18:
{
double v6;
long long b6;
double b7;
b6 = v4;
b7 = (gea_body_fn_decl_f3_16((gea_arg_6)));
if (!((gea_arg_7) < (0))) goto block23;
v6 = (-(1));
goto block24;
block23:
{
double v37;
v37 = gea_body_fn_decl_f3_40((gea_arg_7), (0.01), (1));
v6 = v37;
}
block24:
{
bool v7;
double b8;
bool v41;
b8 = v6;
v41 = (gea_this->stepEnabled->elementIntegerAtIndex((b3))) == (b4);
if (!(v41)) goto block26;
v7 = ((gea_this->stepTie->elementIntegerAtIndex((b3))) == (b5));
goto block27;
block26:
v7 = v41;
block27:
{
bool v8;
if (!(v7)) goto block29;
v8 = ((gea_this->stepRatchet->elementIntegerAtIndex((b3))) == (b6));
goto block30;
block29:
v8 = v7;
block30:
{
bool v9;
if (!(v8)) goto block32;
{
double v54;
v54 = std::fabs(static_cast<double>(((gea_this->stepLevel->elementAtIndex((b3))) - (b7))));
v9 = (v54 < (0.000001));
goto block33;
}
block32:
v9 = v8;
block33:
if (!(v9)) goto block39;
{
bool v10;
double v60;
v60 = std::fabs(static_cast<double>(((gea_this->stepGateOverride->elementAtIndex((b3))) - (b8))));
v10 = (v60 < (0.000001));
if (!(v10)) goto block39;
return;
}
block39:
gea_this->stepEnabled->setElementIntegerAtIndex((b3), (b4));
gea_this->stepTie->setElementIntegerAtIndex((b3), (b5));
gea_this->stepRatchet->setElementIntegerAtIndex((b3), (b6));
gea_this->stepLevel->setElementAtIndex((b3), (b7));
gea_this->stepGateOverride->setElementAtIndex((b3), (b8));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_this);
return;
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
long long gea_body_fn_decl_f1_1964(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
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
v8 = gea_body_fn_decl_f1_966(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepEnabled->elementIntegerAtIndex(v8));
}
}
block4:
return (0);
}
long long gea_body_fn_decl_f1_2003(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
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
v8 = gea_body_fn_decl_f1_966(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepTie->elementIntegerAtIndex(v8));
}
}
block4:
return (0);
}
long long gea_body_fn_decl_f1_2042(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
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
v8 = gea_body_fn_decl_f1_966(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepRatchet->elementIntegerAtIndex(v8));
}
}
block4:
return (1);
}
double gea_body_fn_decl_f1_2081(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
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
v8 = gea_body_fn_decl_f1_966(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepLevel->elementAtIndex(v8));
}
}
block4:
return (1);
}
double gea_body_fn_decl_f1_2120(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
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
v8 = gea_body_fn_decl_f1_966(gea_this, (gea_arg_0), (gea_arg_1), (b0));
return (gea_this->stepGateOverride->elementAtIndex(v8));
}
}
block4:
return (-(1));
}
long long gea_body_fn_decl_f1_2160(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0) {
long long b0;
double b1;
double b2;
long long v6;
b0 = gea_arg_0;
b1 = (gea_this->selectedBank);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f1_1696(gea_this));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f1_1964(gea_this, (b1), (b2), (b0));
if (!((v6) == 0LL)) goto block3;
return (0);
block3:
{
long long v0;
double v11;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v11 = gea_body_fn_decl_f1_2081(gea_this, (b1), (b2), (b0));
if (!(v11 >= (0.94))) goto block5;
v0 = (2);
goto block6;
block5:
v0 = (1);
block6:
return v0;
}
}
long long gea_body_fn_decl_f1_2212(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0) {
long long b0;
double v0;
double v1;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f1_1696(gea_this);
return (gea_body_fn_decl_f1_2003(gea_this, v0, v1, (b0)));
}
long long gea_body_fn_decl_f1_2233(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0) {
long long b0;
double b1;
double b2;
long long v7;
b0 = gea_arg_0;
b1 = (gea_this->selectedBank);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f1_1696(gea_this));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v7 = gea_body_fn_decl_f1_1964(gea_this, (b1), (b2), (b0));
if (!((v7) == 0LL)) goto block3;
return (0);
block3:
{
long long v1;
double b3;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f1_2120(gea_this, (b1), (b2), (b0)));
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
void gea_body_fn_decl_f1_2342(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0, double gea_arg_1) {
double b0;
b0 = (gea_body_fn_decl_f3_16((gea_arg_1)));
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
gea_body_fn_decl_f1_1489(gea_this);
return;
}
double gea_body_fn_decl_f1_2497(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_this->depth) * (100))))));
block3:
if (!(((b0)) == 1LL)) goto block6;
return (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product(((0.01) + (gea::float64Product((gea_this->gate) * (0.99)))) * (100))))));
block6:
if (!(((b0)) == 2LL)) goto block9;
return (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_this->mix) * (100))))));
block9:
if (!(((b0)) == 3LL)) goto block12;
return (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_this->swing) * (100))))));
block12:
return (0);
}
void gea_body_fn_decl_f1_2578(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0, double gea_arg_1) {
long long b0;
double b1;
b0 = gea_arg_0;
b1 = (gea_body_fn_decl_f3_16((gea_arg_1)));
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
gea_body_fn_decl_f1_1426(gea_this);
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
gea_body_fn_decl_f1_1459(gea_this);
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
gea_body_fn_decl_f1_1459(gea_this);
goto block9;
}
}
block20:
if (!(((b0)) == 103LL)) goto block32;
{
double v44;
double b5;
v44 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((14)) - (1))))));
b5 = (gea_body_fn_decl_f3_40(v44, (0), (static_cast<long long>((14)) - (1))));
if (!((gea_this->divisionIndex) != (b5))) goto block9;
gea_this->divisionIndex = (b5);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1459(gea_this);
goto block9;
}
block32:
if (!(((b0)) == 104LL)) goto block38;
{
double v57;
double b6;
v57 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>(((1) + (gea::float64Product((b1) * (static_cast<long long>((32)) - (1)))))));
b6 = (gea_body_fn_decl_f3_40(v57, (1), (32)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1610(gea_this, (b6));
goto block9;
}
block38:
if (!(((b0)) == 110LL)) goto block41;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_2342(gea_this, (3), (b1));
goto block9;
block41:
if (!(((b0)) == 105LL)) goto block44;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_2342(gea_this, (1), (b1));
goto block9;
block44:
if (!(((b0)) == 109LL)) goto block47;
{
double v71;
double b7;
v71 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((4)) - (1))))));
b7 = (gea_body_fn_decl_f3_40(v71, (0), (static_cast<long long>((4)) - (1))));
if (!((gea_this->shapeId) != (b7))) goto block9;
gea_this->shapeId = (b7);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_this);
goto block9;
}
block47:
if (!(((b0)) == 108LL)) goto block53;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_2342(gea_this, (0), (b1));
goto block9;
block53:
if (!(((b0)) == 111LL)) goto block56;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_2342(gea_this, (2), (b1));
goto block9;
block56:
if (!(((b0)) == 113LL)) goto block59;
{
double v89;
double b8;
v89 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((4)) - (1))))));
b8 = (gea_body_fn_decl_f3_40(v89, (0), (static_cast<long long>((4)) - (1))));
if (!((gea_this->stereoMode) != (b8))) goto block9;
gea_this->stereoMode = (b8);
if (!((b8) != (3))) goto block65;
gea_this->editingChannel = (0);
block65:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_this);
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
gea_body_fn_decl_f1_1426(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_this);
goto block9;
}
}
block68:
if (!(((b0)) == 116LL)) goto block77;
{
double v111;
double b10;
v111 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((6)) - (1))))));
b10 = (gea_body_fn_decl_f3_40(v111, (0), (static_cast<long long>((6)) - (1))));
if (!((gea_this->chainMode) != (b10))) goto block9;
gea_this->chainMode = (b10);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1426(gea_this);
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
gea_body_fn_decl_f1_1426(gea_this);
goto block9;
}
}
block83:
if (!(((b0)) == 118LL)) goto block9;
{
double v131;
double b12;
v131 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((16)) - (1))))));
b12 = (gea_body_fn_decl_f3_40(v131, (0), (static_cast<long long>((16)) - (1))));
if (!((gea_this->presetIndex) != (b12))) goto block9;
gea_this->presetIndex = (b12);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1426(gea_this);
}
block9:
return;
}
void gea_body_fn_decl_f1_3182(const gea::Ref<gea_class_decl_f1_654>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9) {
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
b6 = (gea_body_fn_decl_f3_16((gea_arg_1)));
b7 = (gea_body_fn_decl_f3_16((gea_arg_2)));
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
b12 = (gea_body_fn_decl_f3_40((gea_arg_7), (30), (300)));
b13 = (gea_body_fn_decl_f3_16((gea_arg_8)));
b14 = (gea_body_fn_decl_f3_16((gea_arg_9)));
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
gea_body_fn_decl_f1_1426(gea_this);
block51:
if (!(b16)) goto block54;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1459(gea_this);
block54:
if (!(b17)) goto block57;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1549(gea_this);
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
long long gea_body_fn_decl_f7_332_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& , double gea_arg_0, double gea_arg_1, const gea::Ref<gea_class_decl_f1_654>& gea_arg_2) {
bool v3;
v3 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (216), (12), (26), (30));
if (!(v3)) goto block3;
return (1);
block3:
{
bool v6;
v6 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (434), (12), (26), (30));
if (!(v6)) goto block6;
return (2);
block6:
{
bool v9;
v9 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (492), (12), (54), (30));
if (!(v9)) goto block9;
return (3);
block9:
{
bool v12;
v12 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (550), (12), (54), (30));
if (!(v12)) goto block12;
return (4);
block12:
{
bool v15;
v15 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (616), (12), (86), (30));
if (!(v15)) goto block15;
return (5);
block15:
{
bool v18;
v18 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (710), (12), (54), (30));
if (!(v18)) goto block18;
return (6);
block18:
{
bool v21;
v21 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (776), (12), (104), (30));
if (!(v21)) goto block21;
return (7);
block21:
{
bool v24;
v24 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (176), (76), (80), (24));
if (!(v24)) goto block24;
return (8);
block24:
{
bool v27;
v27 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (34), (106), (112), (40));
if (!(v27)) goto block27;
return (9);
block27:
{
bool v30;
v30 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (154), (106), (102), (40));
if (!(v30)) goto block30;
return (10);
block30:
{
bool v33;
v33 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (154), (160), (28), (28));
if (!(v33)) goto block33;
return (11);
block33:
{
bool v36;
v36 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (226), (160), (28), (28));
if (!(v36)) goto block36;
return (12);
block36:
{
long long b0;
double v37;
double v38;
b0 = (0);
v37 = gea_arg_0;
v38 = gea_arg_1;
block37:
if (!(((b0)) < 4LL)) goto block41;
{
long long v42;
bool v43;
v42 = gea_body_fn_decl_f8_882((b0));
v43 = gea_body_fn_decl_f3_122(v37, v38, v42, (146), (38));
if (v43) goto block42;
b0 = ((b0) + 1);
goto block37;
block42:
return ((100) + (b0));
}
block41:
{
bool v50;
v50 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (336), (224), (56), (20));
if (!(v50)) goto block47;
return (13);
block47:
{
bool v53;
v53 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (396), (224), (56), (20));
if (!(v53)) goto block50;
return (14);
block50:
if (!((gea_arg_2->stereoMode) == (3))) goto block53;
{
bool v58;
v58 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (462), (224), (30), (20));
if (!(v58)) goto block56;
return (15);
block56:
{
bool v61;
v61 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (496), (224), (30), (20));
if (!(v61)) goto block53;
return (16);
}
}
block53:
{
bool v64;
v64 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (540), (224), (128), (20));
if (!(v64)) goto block62;
return (17);
block62:
{
bool v67;
v67 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (678), (224), (104), (20));
if (!(v67)) goto block65;
return (18);
block65:
{
long long b4;
double b5;
long long b1;
long long v70;
double v71;
if (!(static_cast<bool>(gea_arg_2))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f1_1679(gea_arg_2));
if (!(static_cast<bool>(gea_arg_2))) gea::host::throwGetPropertyOfNullish<void>();
b5 = (gea_body_fn_decl_f1_1601(gea_arg_2));
b1 = (0);
v70 = b4;
v71 = b5;
block66:
if (!(((b1)) < 16LL)) goto block70;
{
long long b3;
b3 = (v70 + (b1));
if (!((b3) >= gea::integerBoundGreaterEqual(v71))) goto block73;
block67:
b1 = ((b1) + 1);
goto block66;
block73:
{
double b2;
b2 = (gea_body_fn_decl_f8_913((b1)));
if (!((b1) < (static_cast<long long>((16)) - (1)))) goto block79;
{
bool v0;
v0 = (((b3) + (1)) < gea::integerBoundLess((b5)));
if (!(v0)) goto block79;
{
bool v95;
v95 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), ((b2) + (44.5)), (static_cast<long long>((256)) + (12)), (8), (static_cast<long long>((98)) - (24)));
if (!(v95)) goto block79;
return ((300) + (b1));
}
}
block79:
{
bool v105;
v105 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), ((b2) + (2)), ((static_cast<long long>((256)) + (98)) - (22)), ((44.5) - (4)), (20));
if (!(v105)) goto block85;
return ((400) + (b1));
block85:
{
bool v111;
v111 = gea_body_fn_decl_f3_70((gea_arg_0), (gea_arg_1), (b2), (256), (44.5), (98));
if (!(v111)) goto block67;
return ((200) + (b1));
}
}
}
}
block70:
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
long long gea_body_fn_decl_f7_332(const gea::Ref<gea_class_decl_f7_329>& gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f1_654> gea_arg_2) {
return gea_body_fn_decl_f7_332_stable_borrow(gea_this, std::move(gea_arg_0), std::move(gea_arg_1), gea_arg_2);
}
void gea_body_fn_decl_f7_716_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& , const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, double gea_arg_6) {
double v0;
long long b0;
long long b1;
long long b2;
long long b3;
double b4;
bool b5;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_3;
b3 = gea_arg_4;
b4 = (gea_arg_0->selectedBank);
b5 = ((gea_arg_0->stereoMode) == (3));
if (!(b5)) goto block2;
v0 = (gea_arg_0->editingChannel);
goto block3;
block2:
v0 = (2);
block3:
{
double b6;
b6 = v0;
if (!(b5)) goto block5;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1715(gea_arg_0, (b4), (gea_arg_0->editingChannel), (b0), (b1), (b2), (b3), (gea_arg_5), (gea_arg_6));
goto block6;
block5:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1715(gea_arg_0, (b4), (0), (b0), (b1), (b2), (b3), (gea_arg_5), (gea_arg_6));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1715(gea_arg_0, (b4), (1), (b0), (b1), (b2), (b3), (gea_arg_5), (gea_arg_6));
block6:
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_317(gea_arg_0->events, (b4), (b6), (b0), (b1), (b2), (b3), (gea_arg_5), (gea_arg_6));
return;
}
}
void gea_body_fn_decl_f7_716(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, double gea_arg_6) {
return gea_body_fn_decl_f7_716_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), std::move(gea_arg_6));
}
void gea_body_fn_decl_f7_832_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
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
b1 = (gea_body_fn_decl_f7_332_stable_borrow(gea_this, (gea_arg_1), (gea_arg_2), gea_arg_0));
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
gea_body_fn_decl_f1_1426(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_295(gea_arg_0->events, (116), ((b2) / (static_cast<long long>((6)) - (1))));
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
gea_body_fn_decl_f1_1426(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
if (!((gea_arg_0->quantize) != (0))) goto block35;
v6 = (1);
goto block36;
block35:
v6 = (0);
block36:
gea_body_fn_decl_f5_295(gea_arg_0->events, (117), v6);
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
gea_body_fn_decl_f1_1426(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
if (!((gea_arg_0->bypass) != (0))) goto block44;
v8 = (1);
goto block45;
block44:
v8 = (0);
block45:
gea_body_fn_decl_f5_295(gea_arg_0->events, (100), v8);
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
gea_body_fn_decl_f1_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
if (!((gea_arg_0->syncEnabled) != (0))) goto block56;
v10 = (1);
goto block57;
block56:
v10 = (0);
block57:
gea_body_fn_decl_f5_295(gea_arg_0->events, (101), v10);
return;
}
}
block48:
if (!(((b1)) == 9LL)) goto block60;
{
double v83;
gea_arg_0->activeDragKnob = (100);
gea_arg_0->dragStartY = (gea_arg_2);
v83 = gea_body_fn_decl_f3_16((((gea_arg_0->internalBpm) - (30)) / (270)));
gea_arg_0->dragStartValue = v83;
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_235(gea_arg_0->events, (102));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1459(gea_arg_0);
return;
}
block60:
if (!(((b1)) == 10LL)) goto block63;
{
long long v11;
if (!(((gea::bitwiseAnd((b0), (1)))) != 0LL)) goto block65;
v11 = (-(1));
goto block66;
block65:
v11 = (1);
block66:
{
long long b3;
double b4;
b3 = v11;
b4 = (gea::remainder((((gea_arg_0->divisionIndex) + (b3)) + (14)), (14)));
gea_arg_0->divisionIndex = (b4);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_295(gea_arg_0->events, (103), ((b4) / (static_cast<long long>((14)) - (1))));
return;
}
}
block63:
if (((b1)) == 11LL) goto block70;
{
bool v12;
v12 = (((b1)) == 12LL);
if (v12) goto block70;
if (!(((b1)) >= 100LL)) goto block90;
{
bool v15;
v15 = ((b1) < (static_cast<long long>((100)) + (4)));
if (!(v15)) goto block90;
{
long long b5;
double v113;
b5 = ((b1) - (100));
gea_arg_0->activeDragKnob = (b5);
gea_arg_0->dragStartY = (gea_arg_2);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v113 = gea_body_fn_decl_f1_2296(gea_arg_0, (b5));
gea_arg_0->dragStartValue = v113;
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_235(gea_arg_0->events, (gea_body_fn_decl_f7_292((b5))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1489(gea_arg_0);
return;
}
}
block90:
if (!(((b1)) == 13LL)) goto block93;
if (!((gea_arg_0->gridPage) != (0))) goto block96;
gea_arg_0->gridPage = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_arg_0);
block96:
return;
block93:
if (!(((b1)) == 14LL)) goto block99;
if (!((gea_arg_0->activeLength) > (16))) goto block105;
{
bool v16;
v16 = ((gea_arg_0->gridPage) != (1));
if (!(v16)) goto block105;
gea_arg_0->gridPage = (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_arg_0);
}
block105:
return;
block99:
if (!(((b1)) == 15LL)) goto block111;
{
bool v17;
v17 = ((gea_arg_0->stereoMode) == (3));
if (!(v17)) goto block111;
if (!((gea_arg_0->editingChannel) != (0))) goto block114;
gea_arg_0->editingChannel = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_arg_0);
block114:
return;
}
block111:
if (!(((b1)) == 16LL)) goto block120;
{
bool v18;
v18 = ((gea_arg_0->stereoMode) == (3));
if (!(v18)) goto block120;
if (!((gea_arg_0->editingChannel) != (1))) goto block123;
gea_arg_0->editingChannel = (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_arg_0);
block123:
return;
}
block120:
if (!(((b1)) == 17LL)) goto block126;
{
double b6;
b6 = (gea::remainder(((gea_arg_0->stereoMode) + (1)), (4)));
gea_arg_0->stereoMode = (b6);
if (!((b6) != (3))) goto block129;
gea_arg_0->editingChannel = (0);
block129:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_295(gea_arg_0->events, (113), ((b6) / (static_cast<long long>((4)) - (1))));
return;
}
block126:
if (!(((b1)) == 18LL)) goto block132;
{
double b7;
b7 = (gea::remainder(((gea_arg_0->shapeId) + (1)), (4)));
gea_arg_0->shapeId = (b7);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_295(gea_arg_0->events, (109), ((b7) / (static_cast<long long>((4)) - (1))));
return;
}
block132:
if (!(((b1)) >= 300LL)) goto block138;
{
bool v19;
v19 = ((b1) < (static_cast<long long>((300)) + (16)));
if (!(v19)) goto block138;
{
long long v163;
long long b8;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v163 = gea_body_fn_decl_f1_1679(gea_arg_0);
b8 = (v163 + ((b1) - (300)));
if (!((b8) < gea::integerBoundLess((gea_arg_0->activeLength)))) goto block141;
{
double b9;
double b10;
long long b11;
long long b12;
long long b13;
double b14;
double b15;
b9 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b10 = (gea_body_fn_decl_f1_1696(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b11 = (gea_body_fn_decl_f1_1964(gea_arg_0, (b9), (b10), (b8)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b12 = (gea_body_fn_decl_f1_2003(gea_arg_0, (b9), (b10), (b8)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b13 = (gea_body_fn_decl_f1_2042(gea_arg_0, (b9), (b10), (b8)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b14 = (gea_body_fn_decl_f1_2081(gea_arg_0, (b9), (b10), (b8)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b15 = (gea_body_fn_decl_f1_2120(gea_arg_0, (b9), (b10), (b8)));
if (!(((b11)) == 0LL)) goto block144;
b11 = (1);
block144:
{
long long v20;
if (!(((b12)) != 0LL)) goto block146;
v20 = (0);
goto block147;
block146:
v20 = (1);
block147:
b12 = v20;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_716_stable_borrow(gea_this, gea_arg_0, (b8), (b11), (b12), (b13), (b14), (b15));
}
}
block141:
return;
}
}
block138:
if (!(((b1)) >= 400LL)) goto block153;
{
bool v21;
v21 = ((b1) < (static_cast<long long>((400)) + (16)));
if (!(v21)) goto block153;
{
long long v207;
long long b16;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v207 = gea_body_fn_decl_f1_1679(gea_arg_0);
b16 = (v207 + ((b1) - (400)));
if (!((b16) < gea::integerBoundLess((gea_arg_0->activeLength)))) goto block156;
{
double b17;
double b18;
long long b19;
long long b20;
long long b21;
double b22;
double b23;
b17 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b18 = (gea_body_fn_decl_f1_1696(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b19 = (gea_body_fn_decl_f1_1964(gea_arg_0, (b17), (b18), (b16)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b20 = (gea_body_fn_decl_f1_2003(gea_arg_0, (b17), (b18), (b16)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b21 = (gea_body_fn_decl_f1_2042(gea_arg_0, (b17), (b18), (b16)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b22 = (gea_body_fn_decl_f1_2081(gea_arg_0, (b17), (b18), (b16)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b23 = (gea_body_fn_decl_f1_2120(gea_arg_0, (b17), (b18), (b16)));
if (!(((b19)) == 0LL)) goto block159;
b19 = (1);
block159:
{
bool v22;
bool v239;
v239 = (b23) >= (0);
if (!(v239)) goto block161;
v22 = ((b23) <= (0.4));
goto block162;
block161:
v22 = v239;
block162:
{
double v23;
bool b24;
b24 = v22;
if (!(b24)) goto block164;
v23 = (-(1));
goto block165;
block164:
v23 = (0.25);
block165:
{
double b25;
b25 = v23;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_716_stable_borrow(gea_this, gea_arg_0, (b16), (b19), (b20), (b21), (b22), (b25));
}
}
}
}
block156:
return;
}
}
block153:
if (!(((b1)) >= 200LL)) goto block171;
{
bool v24;
v24 = ((b1) < (static_cast<long long>((200)) + (16)));
if (!(v24)) goto block171;
{
long long v255;
long long b26;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v255 = gea_body_fn_decl_f1_1679(gea_arg_0);
b26 = (v255 + ((b1) - (200)));
if (!((b26) < gea::integerBoundLess((gea_arg_0->activeLength)))) goto block171;
{
double b27;
double b28;
long long b29;
long long b30;
long long b31;
double b32;
double b33;
b27 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b28 = (gea_body_fn_decl_f1_1696(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b29 = (gea_body_fn_decl_f1_1964(gea_arg_0, (b27), (b28), (b26)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b30 = (gea_body_fn_decl_f1_2003(gea_arg_0, (b27), (b28), (b26)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b31 = (gea_body_fn_decl_f1_2042(gea_arg_0, (b27), (b28), (b26)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b32 = (gea_body_fn_decl_f1_2081(gea_arg_0, (b27), (b28), (b26)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b33 = (gea_body_fn_decl_f1_2120(gea_arg_0, (b27), (b28), (b26)));
if (!(((gea::bitwiseAnd((b0), (1)))) != 0LL)) goto block176;
{
long long v25;
long long v287;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v287 = b26;
if (!(((b30)) != 0LL)) goto block178;
v25 = (0);
goto block179;
block178:
v25 = (1);
block179:
gea_body_fn_decl_f7_716_stable_borrow(gea_this, gea_arg_0, v287, (1), v25, (b31), (b32), (b33));
goto block171;
}
block176:
if (!(((gea::bitwiseAnd((b0), (2)))) != 0LL)) goto block182;
{
bool v26;
bool v297;
v297 = (b33) >= (0);
if (!(v297)) goto block184;
v26 = ((b33) <= (0.4));
goto block185;
block184:
v26 = v297;
block185:
{
double v27;
bool b34;
long long v300;
long long v301;
long long v302;
double v303;
b34 = v26;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v300 = b26;
v301 = b30;
v302 = b31;
v303 = b32;
if (!(b34)) goto block187;
v27 = (-(1));
goto block188;
block187:
v27 = (0.25);
block188:
gea_body_fn_decl_f7_716_stable_borrow(gea_this, gea_arg_0, v300, (1), v301, v302, v303, v27);
goto block171;
}
}
block182:
{
long long v28;
if (!(((b29)) == 0LL)) goto block191;
v28 = (0);
goto block192;
block191:
{
long long v29;
if (!((b32) >= (0.94))) goto block194;
v29 = (2);
goto block195;
block194:
v29 = (1);
block195:
v28 = v29;
}
block192:
{
long long b35;
long long b36;
b35 = v28;
b36 = (gea::integerRemainder(((b35) + (1)), (3)));
if (!(((b36)) == 0LL)) goto block197;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_716_stable_borrow(gea_this, gea_arg_0, (b26), (0), (0), (b31), (0.85), (-(1)));
goto block171;
block197:
if (!(((b36)) == 1LL)) goto block200;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_716_stable_borrow(gea_this, gea_arg_0, (b26), (1), (b30), (b31), (0.85), (b33));
goto block171;
block200:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_716_stable_borrow(gea_this, gea_arg_0, (b26), (1), (b30), (b31), (1), (b33));
}
}
}
}
}
block171:
return;
}
block70:
{
long long v13;
if (!(((b1)) == 12LL)) goto block74;
v13 = (1);
goto block75;
block74:
v13 = (-(1));
block75:
{
long long b37;
double b38;
b37 = v13;
b38 = (gea_body_fn_decl_f3_40(((gea_arg_0->activeLength) + (b37)), (1), (32)));
if (!((b38) != (gea_arg_0->activeLength))) goto block78;
gea_arg_0->activeLength = (b38);
if (!((b38) <= (16))) goto block84;
{
bool v14;
v14 = ((gea_arg_0->gridPage) != (0));
if (!(v14)) goto block84;
gea_arg_0->gridPage = (0);
}
block84:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_295(gea_arg_0->events, (104), (((b38) - (1)) / (static_cast<long long>((32)) - (1))));
block78:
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
long long b39;
b39 = v4;
gea_arg_0->selectedBank = (b39);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1426(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_409(gea_arg_0->events, (b39));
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
long long b40;
double b41;
double b42;
b40 = v2;
b41 = (gea::remainder((((gea_arg_0->presetIndex) + (b40)) + (16)), (16)));
gea_arg_0->presetIndex = (b41);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1426(gea_arg_0);
b42 = ((b41) / (static_cast<long long>((16)) - (1)));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_436(gea_arg_0->events, (b41), (b42));
return;
}
}
}
}
void gea_body_fn_decl_f7_832(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
return gea_body_fn_decl_f7_832_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
void gea_body_fn_decl_f7_2326_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, double gea_arg_1, double gea_arg_2) {
double v2;
v2 = gea_arg_0->activeDragKnob;
if (!(v2 >= (0))) goto block3;
{
long long v0;
double b0;
b0 = ((gea_arg_0->dragStartY) - (gea_arg_2));
if (!(v2 == (100))) goto block5;
v0 = (220);
goto block6;
block5:
v0 = (160);
block6:
{
long long b1;
double b2;
double v14;
b1 = v0;
b2 = (gea_body_fn_decl_f3_16(((gea_arg_0->dragStartValue) + ((b0) / (b1)))));
v14 = gea_arg_0->activeDragKnob;
if (!(v14 == (100))) goto block8;
{
double v20;
double b3;
double v25;
v20 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product(((30) + (gea::float64Product((b2) * (270)))) * (10)))));
b3 = (v20 / (10));
v25 = std::fabs(static_cast<double>(((gea_arg_0->internalBpm) - (b3))));
if (!(v25 > (0.0001))) goto block15;
gea_arg_0->internalBpm = (b3);
if (!((gea_arg_0->hostSyncActive) == (0))) goto block14;
gea_arg_0->effectiveBpm = (b3);
block14:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_254(gea_arg_0->events, (102), (((b3) - (30)) / (270)));
goto block15;
}
block8:
{
double b4;
double b5;
double v39;
b4 = v14;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b5 = (gea_body_fn_decl_f1_2296(gea_arg_0, (b4)));
v39 = std::fabs(static_cast<double>(((b5) - (b2))));
if (!(v39 > (0.00001))) goto block15;
{
long long v44;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_2342(gea_arg_0, (b4), (b2));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
v44 = gea_body_fn_decl_f7_292((b4));
gea_body_fn_decl_f5_254(gea_arg_0->events, v44, (b2));
}
}
block15:
return;
}
}
block3:
{
long long b6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b6 = (gea_body_fn_decl_f7_332_stable_borrow(gea_this, (gea_arg_1), (gea_arg_2), gea_arg_0));
if (!((b6) != (gea_arg_0->hoverTarget))) goto block21;
gea_arg_0->hoverTarget = (b6);
if (!(((b6)) >= 100LL)) goto block26;
{
bool v1;
v1 = ((b6) < (static_cast<long long>((100)) + (4)));
if (!(v1)) goto block26;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1489(gea_arg_0);
goto block21;
}
block26:
if (!(((b6)) >= 200LL)) goto block29;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1519(gea_arg_0);
goto block21;
block29:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1426(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1459(gea_arg_0);
block21:
return;
}
}
void gea_body_fn_decl_f7_2326(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2) {
return gea_body_fn_decl_f7_2326_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
void gea_body_fn_decl_f7_2593_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& , const gea::Ref<gea_class_decl_f1_654>& gea_arg_0) {
double v0;
v0 = gea_arg_0->activeDragKnob;
if (!(v0 >= (0))) goto block3;
{
double b0;
b0 = v0;
gea_arg_0->activeDragKnob = (-(1));
if (!((b0) == (100))) goto block5;
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_276(gea_arg_0->events, (102));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1459(gea_arg_0);
goto block3;
block5:
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_276(gea_arg_0->events, (gea_body_fn_decl_f7_292((b0))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1489(gea_arg_0);
}
block3:
if (!((gea_arg_0->pressedTarget) != (0))) goto block9;
gea_arg_0->pressedTarget = (0);
block9:
return;
}
void gea_body_fn_decl_f7_2593(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0) {
return gea_body_fn_decl_f7_2593_stable_borrow(gea_this, gea_arg_0);
}
void gea_body_fn_decl_f7_2675_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_2593_stable_borrow(gea_this, gea_arg_0);
if (!((gea_arg_0->hoverTarget) != (0))) goto block3;
gea_arg_0->hoverTarget = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1398(gea_arg_0);
block3:
return;
}
void gea_body_fn_decl_f7_2675(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0) {
return gea_body_fn_decl_f7_2675_stable_borrow(gea_this, gea_arg_0);
}
void gea_body_fn_decl_f7_2710_stable_borrow(const gea::Ref<gea_class_decl_f7_329>& gea_this, const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
long long v0;
long long b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f7_332_stable_borrow(gea_this, (gea_arg_1), (gea_arg_2), gea_arg_0));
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
b3 = (gea_body_fn_decl_f7_292((b2)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f1_2296(gea_arg_0, (b2)));
b5 = (gea_body_fn_decl_f3_16(((b4) + (gea::float64Product((b1) * (0.05))))));
v32 = std::fabs(static_cast<double>(((b5) - (b4))));
if (!(v32 > (0.000001))) goto block18;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_2342(gea_arg_0, (b2), (b5));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_235(gea_arg_0->events, (b3));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_254(gea_arg_0->events, (b3), (b5));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_276(gea_arg_0->events, (b3));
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
b6 = (gea_body_fn_decl_f3_40(v45, (30), (300)));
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
gea_body_fn_decl_f1_1459(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_235(gea_arg_0->events, (102));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_254(gea_arg_0->events, (102), (b7));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_276(gea_arg_0->events, (102));
}
}
block21:
return;
}
}
void gea_body_fn_decl_f7_2710(const gea::Ref<gea_class_decl_f7_329>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
return gea_body_fn_decl_f7_2710_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f4_110(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_118(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_126(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_134(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_142(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_150(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_158(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f4_166(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f4_174(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<uint32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f4_182(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<uint32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f4_190(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f4_198(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f4_206(const gea::Ref<gea_class_decl_f4_97>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((8192)))));
}
void gea_body_fn_decl_f4_418(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_238(gea_this, (1), (0), (0), (b1), (b2), (0), (0), (0), (b0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f4_449(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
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
gea_body_fn_decl_f4_238(gea_this, (2), (b0), (b1), (b2), (b3), (0), (0), (0), (b4), (0), (0), (0));
return;
}
void gea_body_fn_decl_f4_526(const gea::Ref<gea_class_decl_f4_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_1;
b1 = gea_arg_3;
b2 = gea_arg_5;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_238(gea_this, (4), (gea_arg_0), (b0), (gea_arg_2), (b1), (gea_arg_4), (0), (0), (b2), (0), (0), (0));
return;
}
void gea_body_fn_decl_f4_566(const gea::Ref<gea_class_decl_f4_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, long long gea_arg_6) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_1;
b1 = gea_arg_3;
b2 = gea_arg_5;
b3 = gea_arg_6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_238(gea_this, (5), (gea_arg_0), (b0), (gea_arg_2), (b1), (gea_arg_4), (b2), (0), (b3), (0), (0), (0));
return;
}
void gea_body_fn_decl_f4_609(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_3;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_238(gea_this, (6), (b0), (b1), (gea_arg_2), (gea_arg_2), (gea_arg_2), (0), (0), (b2), (0), (0), (0));
return;
}
void gea_body_fn_decl_f4_643(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_238(gea_this, (7), (b0), (b1), (b2), (b2), (b2), (gea_arg_3), (0), (gea_arg_4), (0), (0), (0));
return;
}
void gea_body_fn_decl_f4_680(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_238(gea_this, (8), (b0), (b1), (b2), (gea_arg_5), (gea_arg_3), (gea_arg_4), (0), (gea_arg_6), (0), (0), (0));
return;
}
void gea_body_fn_decl_f4_723(const gea::Ref<gea_class_decl_f4_97>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_238(gea_this, (9), (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (0), (0), (gea_arg_5), (0), (0), (0));
return;
}
void gea_body_fn_decl_f4_763(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7) {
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
gea_body_fn_decl_f4_238(gea_this, (11), (b0), (b1), (b2), (b3), (b7), (b4), (0), (b5), (b6), (0), (0));
return;
}
}
void gea_body_fn_decl_f4_830_stable_borrow(const gea::Ref<gea_class_decl_f4_97>& gea_this, const std::string& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, long long gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6) {
double v0;
long long b3;
b3 = gea_arg_4;
if (!((gea_arg_5).has_value())) goto block2;
v0 = ((*gea_arg_5));
goto block3;
block2:
v0 = (0);
block3:
{
double v1;
double b4;
b4 = v0;
if (!((gea_arg_6).has_value())) goto block5;
v1 = ((*gea_arg_6));
goto block6;
block5:
v1 = (0);
block6:
{
double b5;
double b6;
long long b1;
long long b7;
long long b0;
long long v9;
gea::runtime::string::Utf16Metadata gea_string_metadata_0;
std::size_t gea_string_metadata_0_units;
bool gea_string_metadata_0_basic_latin;
b5 = v1;
b6 = (gea_this->textArenaUsed);
b1 = (0);
b7 = (static_cast<double>(gea::runtime::string::utf16Length(gea_arg_0)));
b0 = (0);
v9 = b7;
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
gea_body_fn_decl_f4_238(gea_this, (10), (gea_arg_1), (gea_arg_2), (gea_arg_3), (0), (b4), (b5), (0), (b3), (0), (b6), (b1));
return;
}
}
}
void gea_body_fn_decl_f4_830(const gea::Ref<gea_class_decl_f4_97>& gea_this, std::string gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, long long gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6) {
return gea_body_fn_decl_f4_830_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), std::move(gea_arg_6));
}
void gea_body_fn_decl_f6_31_stable_borrow(const gea::Ref<gea_class_decl_f4_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7) {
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
gea_body_fn_decl_f4_526(gea_arg_0, (b0), (b1), (b2), (b3), (b4), (b5));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_566(gea_arg_0, (b0), (b1), (b2), (b3), (b4), (1), (b6));
return;
}
void gea_body_fn_decl_f6_31(gea::Ref<gea_class_decl_f4_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7) {
return gea_body_fn_decl_f6_31_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), std::move(gea_arg_6), std::move(gea_arg_7));
}
void gea_body_fn_decl_f6_84_stable_borrow(const gea::Ref<gea_class_decl_f4_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11) {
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
gea_body_fn_decl_f4_526(gea_arg_0, (b0), (b1), (b2), (b3), (b8), (b4));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_566(gea_arg_0, (b0), (b1), (b2), (b3), (b8), (1), (b5));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_0, gea_arg_5, ((b0) + (gea::float64Product((b2) * (0.5)))), (((b1) + (gea::float64Product((b3) * (0.5)))) + (gea::float64Product((b7) * (0.34)))), (b7), (b6), (gea::Optional<double>{(1)}), (gea::Optional<double>{(b9)}));
return;
}
}
}
}
void gea_body_fn_decl_f6_84(gea::Ref<gea_class_decl_f4_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, long long gea_arg_6, long long gea_arg_7, long long gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11) {
return gea_body_fn_decl_f6_84_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, std::move(gea_arg_6), std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10), std::move(gea_arg_11));
}
void gea_body_fn_decl_f6_182_stable_borrow(const gea::Ref<gea_class_decl_f4_97>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, const std::string& gea_arg_5, const std::string& gea_arg_6, double gea_arg_7, long long gea_arg_8, long long gea_arg_9, long long gea_arg_10, long long gea_arg_11, long long gea_arg_12, bool gea_arg_13) {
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
b9 = (gea_global_decl_f6_12);
b10 = ((gea_global_decl_f6_12) + (gea_global_decl_f6_23));
b11 = ((gea_global_decl_f6_12) + (gea::float64Product((b8) * (gea_global_decl_f6_23))));
b12 = ((b2) + (6));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_680(gea_arg_0, (b0), (b1), (b12), (b9), (b10), (3.5), (b3));
if (!((b8) > (0.004))) goto block9;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_680(gea_arg_0, (b0), (b1), (b12), (b9), (b11), (3.8), (gea_arg_7));
block9:
{
double v2;
long long v38;
long long v39;
long long v40;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_609(gea_arg_0, (b0), (b1), (b2), (b4));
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
gea_body_fn_decl_f4_643(gea_arg_0, v38, v39, v40, v2, v3);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_643(gea_arg_0, (b0), (b1), ((b2) - (4)), (1), (b3));
b13 = (gea::float64Product((b2) * (0.28)));
b14 = ((b2) - (3.5));
b15 = (gea::host::Math::detail::cos_invoke(nullptr, static_cast<double>((b11))));
b16 = (gea::host::Math::detail::sin_invoke(nullptr, static_cast<double>((b11))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_723(gea_arg_0, ((b0) + (gea::float64Product((b15) * (b13)))), ((b1) + (gea::float64Product((b16) * (b13)))), ((b0) + (gea::float64Product((b15) * (b14)))), ((b1) + (gea::float64Product((b16) * (b14)))), (2.4), (gea_arg_7));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v85 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_0, gea_arg_5, (b0), (((b1) - (b2)) - (14)), (10), (b6), v85, v85);
}
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v93 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_0, gea_arg_6, (b0), (((b1) + (b2)) + (21)), (11), (b7), v93, v93);
}
return;
}
}
}
}
}
void gea_body_fn_decl_f6_182(gea::Ref<gea_class_decl_f4_97> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, double gea_arg_7, long long gea_arg_8, long long gea_arg_9, long long gea_arg_10, long long gea_arg_11, long long gea_arg_12, bool gea_arg_13) {
return gea_body_fn_decl_f6_182_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, gea_arg_6, std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10), std::move(gea_arg_11), std::move(gea_arg_12), std::move(gea_arg_13));
}
std::string gea_body_fn_decl_f0_337(double gea_arg_0) {
double b0;
double b1;
b0 = (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_arg_0) * (10))))));
b1 = (gea::host::Math::detail::floor_invoke(nullptr, static_cast<double>(((b0) / (10)))));
return (gea::concatStrings({gea::host::detail::NumberText(static_cast<double>((b1))), ("."), gea::host::detail::NumberText(static_cast<double>(((b0) - (gea::float64Product((b1) * (10))))))}));
}
void gea_body_fn_decl_f0_391_stable_borrow(const gea::Ref<gea_class_decl_f0_388>& , const gea::Ref<gea_class_decl_f1_654>& gea_arg_0, const gea::Ref<gea_class_decl_f4_97>& gea_arg_1) {
long long v0;
std::string v79;
bool b20;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_219(gea_arg_1);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_418(gea_arg_1, (269687295), (900), (420));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_449(gea_arg_1, (0), (0), (900), (54), (202315007));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_723(gea_arg_1, (0), (54), (900), (54), (1), (573126399));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, (20), (14), (6), (26), (3), (4120775679));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, ("MORSE"), (34), (30), (17), (4025744127), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v73 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, ("RHYTHMIC TREMOLO"), (34), (44), (9), (1685095679), v73, v73);
}
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (216), (12), (26), (30), ("<"), (505754367), (707936511), (4025744127), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, (246), (12), (184), (30), (4), (320282623));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_566(gea_arg_1, (246), (12), (184), (30), (4), (1), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v79 = gea_body_fn_decl_f1_495((gea_arg_0->presetIndex));
{ auto&& v83 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, std::move(v79), ((246) + (gea::float64Product((184) * (0.5)))), (static_cast<long long>((12)) + (19)), (10), (4025744127), v83, v83);
}
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (434), (12), (26), (30), (">"), (505754367), (707936511), (4025744127), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
b20 = ((gea_arg_0->selectedBank) == (0));
if (!(b20)) goto block2;
v0 = (1547438847);
goto block3;
block2:
v0 = (505754367);
block3:
{
long long v1;
if (!(b20)) goto block5;
v1 = (4120775679);
goto block6;
block5:
v1 = (707936511);
block6:
{
long long v2;
if (!(b20)) goto block8;
v2 = (4120775679);
goto block9;
block8:
v2 = (2594617599);
block9:
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (492), (12), (54), (30), ("BANK A"), v0, v1, v2, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!((gea_arg_0->playingBank) == (0))) goto block12;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_609(gea_arg_1, (static_cast<long long>((492)) + (8)), (static_cast<long long>((12)) + (7)), (2.5), (886282751));
block12:
{
long long v3;
bool b21;
b21 = ((gea_arg_0->selectedBank) == (1));
if (!(b21)) goto block14;
v3 = (239555839);
goto block15;
block14:
v3 = (505754367);
block15:
{
long long v4;
if (!(b21)) goto block17;
v4 = (584314623);
goto block18;
block17:
v4 = (707936511);
block18:
{
long long v5;
if (!(b21)) goto block20;
v5 = (584314623);
goto block21;
block20:
v5 = (2594617599);
block21:
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (550), (12), (54), (30), ("BANK B"), v3, v4, v5, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!((gea_arg_0->playingBank) == (1))) goto block24;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_609(gea_arg_1, (static_cast<long long>((550)) + (8)), (static_cast<long long>((12)) + (7)), (2.5), (886282751));
block24:
{
long long v6;
double v112;
bool b22;
std::string v114;
std::string v115;
v112 = gea_arg_0->chainMode;
b22 = (v112 >= (2));
v114 = gea_body_fn_decl_f1_367(v112);
gea::concatStringsInto(v115, ("CHAIN "), v114);
if (!(b22)) goto block26;
v6 = (2810968831);
goto block27;
block26:
v6 = (707936511);
block27:
{
long long v7;
if (!(b22)) goto block29;
v7 = (2810968831);
goto block30;
block29:
v7 = (2594617599);
block30:
{
std::string v8;
bool b23;
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (616), (12), (86), (30), std::move(v115), (505754367), v6, v7, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
b23 = ((gea_arg_0->quantize) != (0));
if (!(b23)) goto block32;
gea::detail::assignString(v8, ("Q ON"));
goto block33;
block32:
gea::detail::assignString(v8, ("Q OFF"));
block33:
{
long long v9;
if (!(b23)) goto block35;
v9 = (886282751);
goto block36;
block35:
v9 = (707936511);
block36:
{
long long v10;
if (!(b23)) goto block38;
v10 = (886282751);
goto block39;
block38:
v10 = (1685095679);
block39:
{
std::string v11;
bool b24;
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (710), (12), (54), (30), std::move(v8), (505754367), v9, v10, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
b24 = ((gea_arg_0->bypass) != (0));
if (!(b24)) goto block41;
gea::detail::assignString(v11, ("BYPASSED"));
goto block42;
block41:
gea::detail::assignString(v11, ("ACTIVE"));
block42:
{
long long v12;
if (!(b24)) goto block44;
v12 = (991239935);
goto block45;
block44:
v12 = (321594623);
block45:
{
long long v13;
if (!(b24)) goto block47;
v13 = (4097793791);
goto block48;
block47:
v13 = (886282751);
block48:
{
long long v14;
if (!(b24)) goto block50;
v14 = (4097793791);
goto block51;
block50:
v14 = (886282751);
block51:
{
std::string v15;
bool b25;
bool b26;
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (776), (12), (104), (30), std::move(v11), v12, v13, v14, (gea::Optional<double>{(10)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f6_31_stable_borrow(gea_arg_1, (20), (66), (248), (140), (8), (387720447), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, ("CLOCK & TIMING"), (static_cast<long long>((20)) + (14)), (static_cast<long long>((66)) + (21)), (10), (2594617599), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
b25 = ((gea_arg_0->syncEnabled) != (0));
b26 = ((gea_arg_0->hostSyncActive) != (0));
if (!(b26)) goto block53;
gea::detail::assignString(v15, ("DAW LOCK"));
goto block54;
block53:
{
std::string v16;
if (!(b25)) goto block56;
gea::detail::assignString(v16, ("SYNC ON"));
goto block57;
block56:
gea::detail::assignString(v16, ("INT CLK"));
block57:
gea::detail::assignString(v15, std::move(v16));
}
block54:
{
long long v17;
if (!(b26)) goto block59;
v17 = (239555839);
goto block60;
block59:
{
long long v18;
if (!(b25)) goto block62;
v18 = (1547438847);
goto block63;
block62:
v18 = (505754367);
block63:
v17 = v18;
}
block60:
{
long long v19;
if (!(b26)) goto block65;
v19 = (584314623);
goto block66;
block65:
{
long long v20;
if (!(b25)) goto block68;
v20 = (4120775679);
goto block69;
block68:
v20 = (707936511);
block69:
v19 = v20;
}
block66:
{
long long v21;
if (!(b26)) goto block71;
v21 = (584314623);
goto block72;
block71:
{
long long v22;
if (!(b25)) goto block74;
v22 = (4120775679);
goto block75;
block74:
v22 = (2594617599);
block75:
v21 = v22;
}
block72:
{
long long v23;
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (176), (76), (80), (24), std::move(v15), v17, v19, v21, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, (34), (106), (112), (40), (5), (320282623));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b26)) goto block77;
v23 = (584314623);
goto block78;
block77:
v23 = (707936511);
block78:
{
long long v24;
double v158;
std::string v159;
double v161;
long long v162;
gea_body_fn_decl_f4_566(gea_arg_1, (34), (106), (112), (40), (5), (1), v23);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v158 = gea_body_fn_decl_f1_907(gea_arg_0);
v159 = gea_body_fn_decl_f0_337(v158);
v161 = (34) + (gea::float64Product((112) * (0.5)));
v162 = static_cast<long long>((106)) + (24);
if (!(b26)) goto block80;
v24 = (584314623);
goto block81;
block80:
v24 = (4120775679);
block81:
{
std::string v25;
{ auto&& v164 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, std::move(v159), v161, v162, (16), v24, v164, v164);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b26)) goto block83;
gea::detail::assignString(v25, ("HOST BPM"));
goto block84;
block83:
gea::detail::assignString(v25, ("INT BPM"));
block84:
{
std::string v26;
std::string v173;
double v205;
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, std::move(v25), ((34) + (gea::float64Product((112) * (0.5)))), (static_cast<long long>((106)) + (35)), (8), (1685095679), (gea::Optional<double>{(1)}), (gea::Optional<double>{(0)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, (154), (106), (102), (40), (5), (320282623));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_566(gea_arg_1, (154), (106), (102), (40), (5), (1), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v173 = gea_body_fn_decl_f1_259((gea_arg_0->divisionIndex));
{ auto&& v177 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, std::move(v173), ((154) + (gea::float64Product((102) * (0.5)))), (static_cast<long long>((106)) + (24)), (15), (4025744127), v177, v177);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, ("DIVISION"), ((154) + (gea::float64Product((102) * (0.5)))), (static_cast<long long>((106)) + (35)), (8), (1685095679), (gea::Optional<double>{(1)}), (gea::Optional<double>{(0)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, ("PATTERN LENGTH"), (static_cast<long long>((20)) + (14)), (static_cast<long long>((160)) + (18)), (9), (2594617599), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (154), (160), (28), (28), ("-"), (505754367), (707936511), (4025744127), (gea::Optional<double>{(13)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, (186), (160), (36), (28), (4), (320282623));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_566(gea_arg_1, (186), (160), (36), (28), (4), (1), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v196 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, static_cast<std::string>((std::string(gea::host::detail::toString(static_cast<double>((gea_arg_0->activeLength)))))), ((186) + (gea::float64Product((36) * (0.5)))), (static_cast<long long>((160)) + (18)), (12), (4025744127), v196, v196);
}
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (226), (160), (28), (28), ("+"), (505754367), (707936511), (4025744127), (gea::Optional<double>{(13)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f6_31_stable_borrow(gea_arg_1, (282), (66), (598), (140), (8), (387720447), (707936511));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, ("MODULATION & ENVELOPE"), (static_cast<long long>((282)) + (16)), (static_cast<long long>((66)) + (21)), (10), (2594617599), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v205 = gea_arg_0->isPlaying;
if (!(v205 != (0))) goto block86;
gea::detail::assignString(v26, ("TRANSPORT RUN"));
goto block87;
block86:
gea::detail::assignString(v26, ("STANDBY"));
block87:
{
long long v27;
long long v208;
long long v209;
v208 = (static_cast<long long>((282)) + (598)) - (16);
v209 = static_cast<long long>((66)) + (21);
if (!(v205 != (0))) goto block89;
v27 = (886282751);
goto block90;
block89:
v27 = (1685095679);
block90:
{
bool v28;
gea::Ref<gea::ArrayObject<std::string>> v213;
gea::Ref<gea::ArrayObject<std::string>> b18;
gea::Ref<gea::ArrayObject<double>> v214;
gea::Ref<gea::ArrayObject<double>> b19;
long long b0;
gea::ArrayObject<std::string>::Cell* gea_dense_0;
gea::ArrayObject<double>::Cell* gea_dense_1;
bool gea_dense_ok_0;
double b2;
double b3;
bool b1;
long long v229;
std::optional<std::string> gea_dense_read_103;
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, std::move(v26), v208, v209, (9), v27, (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
v213 = gea::makeRef<gea::ArrayObject<std::string>>();
v213->push(("DEPTH"));
v213->push(("GATE"));
v213->push(("MIX"));
v213->push(("SWING"));
b18 = std::move(v213);
v214 = gea::makeRef<gea::ArrayObject<double>>();
v214->push((4120775679));
v214->push((584314623));
v214->push((886282751));
v214->push((2810968831));
b19 = std::move(v214);
b0 = (0);
gea_dense_0 = b18->cells.data();
gea_dense_1 = b19->cells.data();
gea_dense_ok_0 = b18->hasOrdinaryDenseStorage() && b18->holes.empty() && gea::denseIndexWindow(b18->cells.size(), b0, 0, (4), 1, false, false) && b19->hasOrdinaryDenseStorage() && b19->holes.empty() && gea::denseIndexWindow(b19->cells.size(), b0, 0, (4), 1, false, false);
block91:
if (!(((b0)) < 4LL)) goto block95;
{
bool v223;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f1_2296(gea_arg_0, (b0)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f1_2497(gea_arg_0, (b0)));
v223 = (gea_arg_0->activeDragKnob) == (b0);
if (!(v223)) goto block97;
v28 = v223;
goto block98;
block97:
v28 = ((gea_arg_0->hoverTarget) == ((100) + (b0)));
block98:
b1 = v28;
v229 = gea_body_fn_decl_f8_882((b0));
gea_body_fn_decl_f6_182_stable_borrow(gea_arg_1, v229, (146), (28), (b2), static_cast<std::string>(((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_0[static_cast<std::size_t>((b0))].value : std::as_const(gea_dense_read_103.emplace(b18->readElementAtIndex((b0))))))), static_cast<std::string>((gea::concatStrings({gea::host::detail::NumberText(static_cast<double>((b3))), ("%")}))), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_1[static_cast<std::size_t>((b0))].value : b19->readElementAtIndex((b0)))), (674316543), (556283135), (960780287), (2594617599), (4025744127), (b1));
b0 = ((b0) + 1);
goto block91;
}
block95:
{
std::string v29;
gea_body_fn_decl_f6_31_stable_borrow(gea_arg_1, (20), (218), (860), (186), (8), (387720447), (707936511));
if (!((gea_arg_0->selectedBank) == (0))) goto block100;
gea::detail::assignString(v29, ("BANK A"));
goto block101;
block100:
gea::detail::assignString(v29, ("BANK B"));
block101:
{
std::string v30;
std::string b27;
gea::detail::assignString(b27, std::move(v29));
if (!((gea_arg_0->stereoMode) == (3))) goto block103;
{
std::string v31;
if (!((gea_arg_0->editingChannel) == (0))) goto block106;
gea::detail::assignString(v31, (" [L]"));
goto block107;
block106:
gea::detail::assignString(v31, (" [R]"));
block107:
gea::detail::assignString(v30, std::move(v31));
goto block104;
}
block103:
gea::detail::assignString(v30, (""));
block104:
{
long long v32;
std::string b28;
std::string v246;
long long v247;
long long v248;
gea::detail::assignString(b28, std::move(v30));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea::concatStringsInto(v246, ("STEP SEQUENCER - "), b27, b28);
v247 = static_cast<long long>((20)) + (14);
v248 = static_cast<long long>((218)) + (20);
if (!((gea_arg_0->selectedBank) == (0))) goto block109;
v32 = (4120775679);
goto block110;
block109:
v32 = (584314623);
block110:
{
bool v33;
double v253;
bool b29;
bool b30;
bool v257;
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, std::move(v246), v247, v248, (10), v32, (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
v253 = gea_arg_0->gridPage;
b29 = (v253 == (0));
b30 = ((gea_arg_0->activeLength) > (16));
v257 = v253 == (1);
if (!(v257)) goto block112;
v33 = (b30);
goto block113;
block112:
v33 = v257;
block113:
{
long long v34;
bool b31;
b31 = v33;
if (!(b29)) goto block115;
v34 = (1547438847);
goto block116;
block115:
v34 = (505754367);
block116:
{
long long v35;
if (!(b29)) goto block118;
v35 = (4120775679);
goto block119;
block118:
v35 = (707936511);
block119:
{
long long v36;
if (!(b29)) goto block121;
v36 = (4120775679);
goto block122;
block121:
v36 = (2594617599);
block122:
{
long long v37;
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (336), (224), (56), (20), ("1-16"), v34, v35, v36, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(b31)) goto block124;
v37 = (239555839);
goto block125;
block124:
v37 = (505754367);
block125:
{
long long v38;
if (!(b31)) goto block127;
v38 = (584314623);
goto block128;
block127:
{
long long v39;
if (!(b30)) goto block130;
v39 = (707936511);
goto block131;
block130:
v39 = (505688319);
block131:
v38 = v39;
}
block128:
{
long long v40;
if (!(b31)) goto block133;
v40 = (584314623);
goto block134;
block133:
{
long long v41;
if (!(b30)) goto block136;
v41 = (2594617599);
goto block137;
block136:
v41 = (1685095679);
block137:
v40 = v41;
}
block134:
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (396), (224), (56), (20), ("17-32"), v37, v38, v40, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!((gea_arg_0->stereoMode) == (3))) goto block140;
{
long long v42;
bool b32;
b32 = ((gea_arg_0->editingChannel) == (0));
if (!(b32)) goto block142;
v42 = (1547438847);
goto block143;
block142:
v42 = (505754367);
block143:
{
long long v43;
if (!(b32)) goto block145;
v43 = (4120775679);
goto block146;
block145:
v43 = (707936511);
block146:
{
long long v44;
if (!(b32)) goto block148;
v44 = (4120775679);
goto block149;
block148:
v44 = (2594617599);
block149:
{
long long v45;
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (462), (224), (30), (20), ("L"), v42, v43, v44, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(!(b32))) goto block151;
v45 = (239555839);
goto block152;
block151:
v45 = (505754367);
block152:
{
long long v46;
if (!(!(b32))) goto block154;
v46 = (584314623);
goto block155;
block154:
v46 = (707936511);
block155:
{
long long v47;
if (!(!(b32))) goto block157;
v47 = (584314623);
goto block158;
block157:
v47 = (2594617599);
block158:
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (496), (224), (30), (20), ("R"), v45, v46, v47, (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
}
}
}
}
}
}
block140:
{
std::string v293;
std::string v299;
long long b33;
double b34;
bool b35;
long long b4;
long long v308;
double v309;
v293 = gea_body_fn_decl_f1_457((gea_arg_0->stereoMode));
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (540), (224), (128), (20), static_cast<std::string>((gea::concatStrings({("STEREO: "), v293}))), (505754367), (707936511), (2594617599), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
v299 = gea_body_fn_decl_f1_419((gea_arg_0->shapeId));
gea_body_fn_decl_f6_84_stable_borrow(gea_arg_1, (678), (224), (104), (20), std::move(v299), (505754367), (707936511), (2594617599), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b33 = (gea_body_fn_decl_f1_1679(gea_arg_0));
b34 = (gea_arg_0->activeLength);
b35 = ((gea_arg_0->playingBank) == (gea_arg_0->selectedBank));
b4 = (0);
v308 = b33;
v309 = b34;
block159:
if (!(((b4)) < 16LL)) goto block163;
{
bool v48;
long long b15;
double b16;
bool b17;
bool v318;
b15 = (v308 + (b4));
b16 = (gea_body_fn_decl_f8_913((b4)));
b17 = ((b15) < gea::integerBoundLess(v309));
v318 = b17;
if (!(v318)) goto block165;
v48 = (b35);
goto block166;
block165:
v48 = v318;
block166:
{
bool v49;
if (!(v48)) goto block168;
v49 = ((gea_arg_0->playheadStep) == (b15));
goto block169;
block168:
v49 = v48;
block169:
{
bool b14;
b14 = v49;
if (!(b17)) goto block170;
goto block172;
block160:
b4 = ((b4) + 1);
goto block159;
block170:
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, (b16), (256), (44.5), (98), (5), (303439615));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_566(gea_arg_1, (b16), (256), (44.5), (98), (5), (1), (505688319));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, static_cast<std::string>((std::string(gea::host::detail::toString(static_cast<double>(((b15) + (1))))))), ((b16) + (gea::float64Product((44.5) * (0.5)))), (static_cast<long long>((256)) + (15)), (9), (1685095679), (gea::Optional<double>{(1)}), (gea::Optional<double>{(0)}));
goto block160;
block172:
{
long long v50;
long long b11;
long long b12;
long long b13;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b11 = (gea_body_fn_decl_f1_2160(gea_arg_0, (b15)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b12 = (gea_body_fn_decl_f1_2212(gea_arg_0, (b15)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b13 = (gea_body_fn_decl_f1_2233(gea_arg_0, (b15)));
if (!(((b11)) == 0LL)) goto block174;
v50 = (455159039);
goto block175;
block174:
v50 = (723785471);
block175:
{
long long v51;
long long b10;
b10 = v50;
if (!(b14)) goto block177;
v51 = (951974143);
goto block178;
block177:
{
long long v52;
if (!(((b11)) == 2LL)) goto block180;
v52 = (4120775679);
goto block181;
block180:
{
long long v53;
if (!(((b11)) == 1LL)) goto block183;
v53 = (3648456447);
goto block184;
block183:
v53 = (724845823);
block184:
v52 = v53;
}
block181:
v51 = v52;
}
block178:
{
long long v54;
long long b9;
double v353;
b9 = v51;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, (b16), (256), (44.5), (98), (5), (b10));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v353 = b16;
if (!(b14)) goto block186;
v54 = (2);
goto block187;
block186:
v54 = (1);
block187:
{
long long v55;
bool b8;
std::string v361;
double v364;
long long v365;
gea_body_fn_decl_f4_566(gea_arg_1, v353, (256), (44.5), (98), (5), v54, (b9));
b8 = (((gea::integerRemainder((b15), (4)))) == 0LL);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v361 = std::string(gea::host::detail::toString(static_cast<double>(((b15) + (1)))));
v364 = (b16) + (gea::float64Product((44.5) * (0.5)));
v365 = static_cast<long long>((256)) + (15);
if (!(b14)) goto block189;
v55 = (951974143);
goto block190;
block189:
{
long long v56;
if (!(b8)) goto block192;
v56 = (4025744127);
goto block193;
block192:
v56 = (1685095679);
block193:
v55 = v56;
}
block190:
{
long long v57;
if (!(b8)) goto block195;
v57 = (1);
goto block196;
block195:
v57 = (0);
block196:
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, std::move(v361), v364, v365, (9), v55, (gea::Optional<double>{(1)}), (gea::Optional<double>{v57}));
if (!(((b11)) > 0LL)) goto block198;
{
long long v58;
if (!(((b11)) == 2LL)) goto block200;
v58 = (44);
goto block201;
block200:
v58 = (29);
block201:
{
long long v59;
long long b6;
long long b7;
b6 = v58;
b7 = ((static_cast<long long>((256)) + (69)) - (b6));
if (!(((b11)) == 2LL)) goto block203;
v59 = (4120775679);
goto block204;
block203:
v59 = (3648456447);
block204:
{
long long b5;
b5 = v59;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, ((b16) + (6)), (b7), ((44.5) - (12)), (b6), (3), (b5));
goto block205;
}
}
}
block198:
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, ((b16) + (10)), (static_cast<long long>((256)) + (46)), ((44.5) - (20)), (4), (2), (724845823));
block205:
{
long long v60;
double v391;
long long v393;
double v394;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v391 = (b16) + (4);
v393 = (static_cast<long long>((256)) + (98)) - (20);
v394 = (44.5) - (8);
if (!(((b13)) != 0LL)) goto block207;
v60 = (991239935);
goto block208;
block207:
v60 = (320282623);
block208:
{
std::string v61;
gea_body_fn_decl_f4_526(gea_arg_1, v391, v393, v394, (15), (3), v60);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(((b13)) != 0LL)) goto block210;
gea::detail::assignString(v61, ("STAC"));
goto block211;
block210:
{
std::string v62;
if (!(((b11)) == 2LL)) goto block213;
gea::detail::assignString(v62, ("ACC"));
goto block214;
block213:
{
std::string v63;
if (!(((b11)) == 1LL)) goto block216;
gea::detail::assignString(v63, ("ON"));
goto block217;
block216:
gea::detail::assignString(v63, ("---"));
block217:
gea::detail::assignString(v62, std::move(v63));
}
block214:
gea::detail::assignString(v61, std::move(v62));
}
block211:
{
long long v64;
double v405;
long long v407;
v405 = (b16) + (gea::float64Product((44.5) * (0.5)));
v407 = (static_cast<long long>((256)) + (98)) - (9);
if (!(((b13)) != 0LL)) goto block219;
v64 = (4097793791);
goto block220;
block219:
{
long long v65;
if (!(((b11)) == 2LL)) goto block222;
v65 = (4120775679);
goto block223;
block222:
{
long long v66;
if (!(((b11)) == 1LL)) goto block225;
v66 = (2594617599);
goto block226;
block225:
v66 = (1685095679);
block226:
v65 = v66;
}
block223:
v64 = v65;
}
block220:
{
long long v67;
if (!(((b13)) != 0LL)) goto block228;
v67 = (1);
goto block229;
block228:
v67 = (0);
block229:
{
bool v68;
bool v419;
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, std::move(v61), v405, v407, (8), v64, (gea::Optional<double>{(1)}), (gea::Optional<double>{v67}));
v419 = ((b12)) != 0LL;
if (!(v419)) goto block231;
v68 = ((b4) < (static_cast<long long>((16)) - (1)));
goto block232;
block231:
v68 = v419;
block232:
if (!(v68)) goto block160;
{
bool v69;
v69 = (((b15) + (1)) < gea::integerBoundLess((b34)));
if (!(v69)) goto block160;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_526(gea_arg_1, (((b16) + (44.5)) - (2)), (static_cast<long long>((256)) + (38)), (static_cast<long long>((8)) + (4)), (14), (3), (886282751));
goto block160;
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
block163:
{
long long v70;
double v432;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v432 = gea_arg_0->cycleProgress;
if (!((gea_arg_0->selectedBank) == (0))) goto block240;
v70 = (4120775679);
goto block241;
block240:
v70 = (584314623);
block241:
gea_body_fn_decl_f4_763(gea_arg_1, (34), (374), (560), (10), v432, (4), (320282623), v70);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_830_stable_borrow(gea_arg_1, ("ENV L/R"), (static_cast<long long>((620)) - (4)), (static_cast<long long>((372)) + (11)), (8), (1685095679), (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_763(gea_arg_1, (620), (372), (246), (5), (gea_arg_0->envL), (2), (320282623), (886282751));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_763(gea_arg_1, (620), (static_cast<long long>((372)) + (8)), (246), (5), (gea_arg_0->envR), (2), (320282623), (584314623));
gea_arg_0->dirty = (0);
if (!(static_cast<bool>(gea_arg_0->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_427(gea_arg_0->dirtyRegion);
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
void gea_body_fn_decl_f0_391(const gea::Ref<gea_class_decl_f0_388>& gea_this, gea::Ref<gea_class_decl_f1_654> gea_arg_0, gea::Ref<gea_class_decl_f4_97> gea_arg_1) {
return gea_body_fn_decl_f0_391_stable_borrow(gea_this, gea_arg_0, gea_arg_1);
}
gea::Ref<gea_class_decl_f7_329> gea_body_fn_decl_f9_56(const gea::Ref<gea_class_decl_f9_31>& ) {

return (gea_global_decl_f7_329.construct());
}
gea::Ref<gea_class_decl_f0_388> gea_body_fn_decl_f9_63(const gea::Ref<gea_class_decl_f9_31>& ) {

return (gea_global_decl_f0_388.construct());
}
void gea_body_fn_decl_f9_70(const gea::Ref<gea_class_decl_f9_31>& gea_this) {
long long b0;
b0 = (0);
block1:
if (!(((b0)) < 32LL)) goto block5;
{
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f1_654>>> v2;
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f4_97>>> v4;
v2 = gea_this->states;
gea::runtime::array::push(v2, (((void)((nullptr)), gea::Ref<gea_class_decl_f1_654>{})));
v4 = gea_this->buffers;
gea::runtime::array::push(v4, (((void)((nullptr)), gea::Ref<gea_class_decl_f4_97>{})));
b0 = ((b0) + 1);
goto block1;
}
block5:
return;
}
long long gea_body_fn_decl_f9_178(const gea::Ref<gea_class_decl_f9_31>& gea_this) {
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
gea_this->states->setElementAtIndex(v7, (gea_global_decl_f1_654.construct()));
v9 = b0;
gea_this->buffers->setElementAtIndex(v9, (gea_global_decl_f4_97.construct()));
return (b0);
}
block5:
return (-(1));
}
double gea_body_fn_decl_f9_279(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_832_stable_borrow(gea_this->controller, b0, (gea_arg_1), (gea_arg_2), (gea::Optional<double>{(gea::bitwiseOr((gea_arg_3), (0)))}));
return (b0->revision);
}
double gea_body_fn_decl_f9_330(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_2326_stable_borrow(gea_this->controller, b0, (gea_arg_1), (gea_arg_2));
return (b0->revision);
}
double gea_body_fn_decl_f9_374(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_2593_stable_borrow(gea_this->controller, b0);
return (b0->revision);
}
double gea_body_fn_decl_f9_410(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_2675_stable_borrow(gea_this->controller, b0);
return (b0->revision);
}
double gea_body_fn_decl_f9_446(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_2710_stable_borrow(gea_this->controller, b0, (gea_arg_1), (gea_arg_2), (gea_arg_3));
return (b0->revision);
}
long long gea_body_fn_decl_f9_494(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_2578(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2));
return (1);
}
long long gea_body_fn_decl_f9_536(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_2342(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2));
return (1);
}
long long gea_body_fn_decl_f9_578(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1715(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea::bitwiseOr((gea_arg_2), (0))), (gea::bitwiseOr((gea_arg_3), (0))), (gea::bitwiseOr((gea_arg_4), (0))), (gea::bitwiseOr((gea_arg_5), (0))), (gea::bitwiseOr((gea_arg_6), (0))), (gea_arg_7), (gea_arg_8));
return (1);
}
long long gea_body_fn_decl_f9_659(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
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
gea_body_fn_decl_f1_1549(b0);
}
block9:
return (1);
}
}
}
long long gea_body_fn_decl_f9_750(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_3182(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2), (gea_arg_3), (gea::bitwiseOr((gea_arg_4), (0))), (gea::bitwiseOr((gea_arg_5), (0))), (gea::bitwiseOr((gea_arg_6), (0))), (gea::bitwiseOr((gea_arg_7), (0))), (gea_arg_8), (gea_arg_9), (gea_arg_10));
return (1);
}
double gea_body_fn_decl_f9_836(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f1_654> b0;
gea::Ref<gea_class_decl_f4_97> b1;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
if ((b0 == nullptr)) goto block4;
{
bool v0;
v0 = ((b1 == nullptr));
if (v0) goto block4;
if (!(static_cast<bool>(gea_this->renderer))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f0_391_stable_borrow(gea_this->renderer, b0, b1);
return (b1->count);
}
block4:
return (0);
}
double gea_body_fn_decl_f9_888(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->dirty);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_917(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->dirtyRegion)->isFull);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_948(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->dirtyRegion)->x0);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_979(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->dirtyRegion)->y0);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f9_1010(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
gea::Ref<gea_class_decl_f3_175> v4;
double v5;
v4 = b0->dirtyRegion;
if (!(static_cast<bool>(v4))) gea::host::throwGetPropertyOfNullish<void>();
v5 = gea_body_fn_decl_f3_474(v4);
v0 = v5;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_1042(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
gea::Ref<gea_class_decl_f3_175> v4;
long long v5;
v4 = b0->dirtyRegion;
if (!(static_cast<bool>(v4))) gea::host::throwGetPropertyOfNullish<void>();
v5 = gea_body_fn_decl_f3_498(v4);
v0 = v5;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_1074(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->events)->count);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_1105(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f1_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f5_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->types)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f9_1164(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f1_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f5_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->idA)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f9_1223(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f1_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f5_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->idB)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f9_1282(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f1_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f5_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->idC)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
double gea_body_fn_decl_f9_1341(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f1_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f5_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->valA)->elementAtIndex((b1)));
}
block7:
return (0);
}
double gea_body_fn_decl_f9_1400(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f1_654> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f5_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->valB)->elementAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f9_1459(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
{
gea::Ref<gea_class_decl_f5_55> v3;
v3 = b0->events;
if (!(static_cast<bool>(v3))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_223(v3);
return (1);
}
}
double gea_body_fn_decl_f9_1492(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f4_97> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->count);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_1521(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f9_1577(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f9_1633(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f9_1689(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f9_1745(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f9_1801(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f9_1857(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
long long gea_body_fn_decl_f9_1913(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
long long gea_body_fn_decl_f9_1969(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
long long gea_body_fn_decl_f9_2025(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
long long gea_body_fn_decl_f9_2081(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f9_2137(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f4_97> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->textArenaUsed);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_2166(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f4_97> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_139(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f9_2222(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
double v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
double v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f1_2296(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f9_2259(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->selectedBank);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f9_2288(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->chainMode);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f9_2317(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->divisionIndex);
goto block3;
block2:
v0 = (10);
block3:
return v0;
}
double gea_body_fn_decl_f9_2346(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->activeLength);
goto block3;
block2:
v0 = (16);
block3:
return v0;
}
double gea_body_fn_decl_f9_2375(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->bypass);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f9_2404(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->presetIndex);
goto block3;
block2:
v0 = (2);
block3:
return v0;
}
long long gea_body_fn_decl_f9_2433(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f1_2160(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_2470(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f1_2212(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f9_2507(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f1_654> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f9_100(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f1_2233(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
[[maybe_unused]] void gea_body_region_node_f9_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f9_31>()> v0;
gea::CallableObject<double()> v2;
gea::CallableObject<double(double)> v3;
gea::CallableObject<double(double, double, double, double)> v4;
gea::CallableObject<double(double, double, double)> v5;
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
gea::Ref<gea_record_type_391> v53;
gea_global_decl_f9_28 = (32);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f9_31>()>{&gea_construct_decl_f9_31_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f9_31>()};
gea_global_decl_f9_31 = std::move(v0);
gea_global_decl_f9_2546 = (gea_global_decl_f9_31.construct());
v2 = gea::CallableObject<double()>{&gea_body_fn_decl_f9_2558_thunk, nullptr};
v3 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2567_thunk, nullptr};
v4 = gea::CallableObject<double(double, double, double, double)>{&gea_body_fn_decl_f9_2580_thunk, nullptr};
v5 = gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f9_2605_thunk, nullptr};
v6 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2626_thunk, nullptr};
v7 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2639_thunk, nullptr};
v8 = gea::CallableObject<double(double, double, double, double)>{&gea_body_fn_decl_f9_2652_thunk, nullptr};
v9 = gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f9_2677_thunk, nullptr};
v10 = gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f9_2698_thunk, nullptr};
v11 = gea::CallableObject<double(double, double, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f9_2719_thunk, nullptr};
v12 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_2764_thunk, nullptr};
v13 = gea::CallableObject<double(double, double, double, double, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f9_2781_thunk, nullptr};
v14 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2834_thunk, nullptr};
v15 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2847_thunk, nullptr};
v16 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2860_thunk, nullptr};
v17 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2873_thunk, nullptr};
v18 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2886_thunk, nullptr};
v19 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2899_thunk, nullptr};
v20 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2912_thunk, nullptr};
v21 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_2925_thunk, nullptr};
v22 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_2938_thunk, nullptr};
v23 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_2955_thunk, nullptr};
v24 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_2972_thunk, nullptr};
v25 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_2989_thunk, nullptr};
v26 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3006_thunk, nullptr};
v27 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3023_thunk, nullptr};
v28 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_3040_thunk, nullptr};
v29 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_3053_thunk, nullptr};
v30 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3066_thunk, nullptr};
v31 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3083_thunk, nullptr};
v32 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3100_thunk, nullptr};
v33 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3117_thunk, nullptr};
v34 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3134_thunk, nullptr};
v35 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3151_thunk, nullptr};
v36 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3168_thunk, nullptr};
v37 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3185_thunk, nullptr};
v38 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3202_thunk, nullptr};
v39 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3219_thunk, nullptr};
v40 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3236_thunk, nullptr};
v41 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_3253_thunk, nullptr};
v42 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3266_thunk, nullptr};
v43 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3283_thunk, nullptr};
v44 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_3300_thunk, nullptr};
v45 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_3313_thunk, nullptr};
v46 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_3326_thunk, nullptr};
v47 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_3339_thunk, nullptr};
v48 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_3352_thunk, nullptr};
v49 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f9_3365_thunk, nullptr};
v50 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3378_thunk, nullptr};
v51 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3395_thunk, nullptr};
v52 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f9_3412_thunk, nullptr};
v53 = gea::makeRef<gea_record_type_391>();
v53->morse_ui_create = std::move(v2);
v53->morse_ui_destroy = std::move(v3);
v53->morse_ui_pointer_down = std::move(v4);
v53->morse_ui_pointer_move = std::move(v5);
v53->morse_ui_pointer_up = std::move(v6);
v53->morse_ui_pointer_cancel = std::move(v7);
v53->morse_ui_wheel = std::move(v8);
v53->morse_ui_set_host_param = std::move(v9);
v53->morse_ui_set_knob = std::move(v10);
v53->morse_ui_sync_step = std::move(v11);
v53->morse_ui_set_playhead = std::move(v12);
v53->morse_ui_update_telemetry = std::move(v13);
v53->morse_ui_render = std::move(v14);
v53->morse_ui_is_dirty = std::move(v15);
v53->morse_ui_dirty_is_full = std::move(v16);
v53->morse_ui_dirty_x = std::move(v17);
v53->morse_ui_dirty_y = std::move(v18);
v53->morse_ui_dirty_w = std::move(v19);
v53->morse_ui_dirty_h = std::move(v20);
v53->morse_ui_event_count = std::move(v21);
v53->morse_ui_event_type = std::move(v22);
v53->morse_ui_event_id_a = std::move(v23);
v53->morse_ui_event_id_b = std::move(v24);
v53->morse_ui_event_id_c = std::move(v25);
v53->morse_ui_event_val_a = std::move(v26);
v53->morse_ui_event_val_b = std::move(v27);
v53->morse_ui_events_clear = std::move(v28);
v53->morse_ui_cmd_count = std::move(v29);
v53->morse_ui_cmd_opcode = std::move(v30);
v53->morse_ui_cmd_x = std::move(v31);
v53->morse_ui_cmd_y = std::move(v32);
v53->morse_ui_cmd_w = std::move(v33);
v53->morse_ui_cmd_h = std::move(v34);
v53->morse_ui_cmd_p0 = std::move(v35);
v53->morse_ui_cmd_p1 = std::move(v36);
v53->morse_ui_cmd_color = std::move(v37);
v53->morse_ui_cmd_color2 = std::move(v38);
v53->morse_ui_cmd_text_offset = std::move(v39);
v53->morse_ui_cmd_text_length = std::move(v40);
v53->morse_ui_text_arena_used = std::move(v41);
v53->morse_ui_text_arena_char = std::move(v42);
v53->morse_ui_get_knob = std::move(v43);
v53->morse_ui_get_bank = std::move(v44);
v53->morse_ui_get_chain = std::move(v45);
v53->morse_ui_get_division = std::move(v46);
v53->morse_ui_get_length = std::move(v47);
v53->morse_ui_get_bypass = std::move(v48);
v53->morse_ui_get_preset = std::move(v49);
v53->morse_ui_get_step_mode = std::move(v50);
v53->morse_ui_get_step_tie = std::move(v51);
v53->morse_ui_get_step_staccato = std::move(v52);
gea_global_decl_f9_2553 = std::move(v53);
gea_global_decl_f9_3429 = (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((0)))));
if (!(((gea_global_decl_f9_3429->length())) > 0LL)) goto block3;
{
gea::Ref<gea_record_type_391> v57;
long long b0;
gea::Ref<gea_record_type_391> v59;
gea::Ref<gea_record_type_391> v61;
gea::Ref<gea_record_type_391> v63;
gea::Ref<gea_record_type_391> v65;
gea::Ref<gea_record_type_391> v67;
gea::Ref<gea_record_type_391> v69;
gea::Ref<gea_record_type_391> v71;
gea::Ref<gea_record_type_391> v73;
gea::Ref<gea_record_type_391> v76;
gea::Ref<gea_record_type_391> v78;
gea::Ref<gea_record_type_391> v81;
double v83;
gea::Ref<gea_record_type_391> v84;
double v86;
double v87;
gea::Ref<gea_record_type_391> v88;
long long v90;
double v91;
gea::Ref<gea_record_type_391> v92;
long long v94;
double v95;
gea::Ref<gea_record_type_391> v96;
long long v98;
double v99;
gea::Ref<gea_record_type_391> v100;
double v102;
double v103;
gea::Ref<gea_record_type_391> v104;
long long v106;
double v107;
gea::Ref<gea_record_type_391> v108;
double v110;
double v111;
gea::Ref<gea_record_type_391> v112;
long long v114;
double v115;
gea::Ref<gea_record_type_391> v116;
long long v118;
double v119;
gea::Ref<gea_record_type_391> v120;
long long v122;
double v123;
gea::Ref<gea_record_type_391> v124;
long long v126;
double v127;
gea::Ref<gea_record_type_391> v128;
double v130;
double v131;
gea::Ref<gea_record_type_391> v132;
double v134;
double v135;
gea::Ref<gea_record_type_391> v136;
long long v138;
double v139;
gea::Ref<gea_record_type_391> v140;
double v142;
double v143;
gea::Ref<gea_record_type_391> v144;
long long v146;
double v147;
gea::Ref<gea_record_type_391> v148;
double v150;
double v151;
gea::Ref<gea_record_type_391> v152;
double v154;
double v155;
gea::Ref<gea_record_type_391> v156;
double v158;
double v159;
gea::Ref<gea_record_type_391> v160;
double v162;
double v163;
gea::Ref<gea_record_type_391> v164;
double v166;
double v167;
gea::Ref<gea_record_type_391> v168;
double v170;
double v171;
gea::Ref<gea_record_type_391> v172;
long long v174;
double v175;
gea::Ref<gea_record_type_391> v176;
long long v178;
double v179;
gea::Ref<gea_record_type_391> v180;
long long v182;
double v183;
gea::Ref<gea_record_type_391> v184;
long long v186;
double v187;
gea::Ref<gea_record_type_391> v188;
double v190;
double v191;
gea::Ref<gea_record_type_391> v192;
long long v194;
double v195;
gea::Ref<gea_record_type_391> v196;
double v198;
double v199;
gea::Ref<gea_record_type_391> v200;
double v202;
double v203;
gea::Ref<gea_record_type_391> v204;
double v206;
double v207;
gea::Ref<gea_record_type_391> v208;
double v210;
double v211;
gea::Ref<gea_record_type_391> v212;
double v214;
double v215;
gea::Ref<gea_record_type_391> v216;
double v218;
double v219;
gea::Ref<gea_record_type_391> v220;
double v222;
double v223;
gea::Ref<gea_record_type_391> v224;
long long v226;
double v227;
gea::Ref<gea_record_type_391> v228;
long long v230;
double v231;
gea::Ref<gea_record_type_391> v232;
long long v234;
double v235;
gea::Ref<gea_record_type_391> v236;
long long v238;
double b1;
v57 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v57))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea::requireIntegralCallResult(gea_body_fn_decl_f9_2558(), 33LL));
v59 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v59))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2580((b0), (0), (0), (0));
v61 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v61))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2605((b0), (0), (0));
v63 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v63))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2626((b0));
v65 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v65))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2639((b0));
v67 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v67))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2652((b0), (0), (0), (0));
v69 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v69))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2677((b0), (108), (0.5));
v71 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v71))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2698((b0), (0), (0.5));
v73 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v73))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2719((b0), (0), (0), (0), (1), (0), (1), (1), (-(1)));
v76 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v76))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2764((b0), (0));
v78 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v78))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f9_2781((b0), (0), (0), (0), (0), (-(1)), (0), (0), (120), (0), (0));
v81 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v81))) gea::host::throwGetPropertyOfNullish<void>();
v83 = gea_body_fn_decl_f9_2834((b0));
v84 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v84))) gea::host::throwGetPropertyOfNullish<void>();
v86 = gea_body_fn_decl_f9_2847((b0));
v87 = v83 + v86;
v88 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v88))) gea::host::throwGetPropertyOfNullish<void>();
v90 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_2860((b0)), 1LL);
v91 = v87 + v90;
v92 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v92))) gea::host::throwGetPropertyOfNullish<void>();
v94 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_2873((b0)), 282LL);
v95 = v91 + v94;
v96 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v96))) gea::host::throwGetPropertyOfNullish<void>();
v98 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_2886((b0)), 266LL);
v99 = v95 + v98;
v100 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v100))) gea::host::throwGetPropertyOfNullish<void>();
v102 = gea_body_fn_decl_f9_2899((b0));
v103 = v99 + v102;
v104 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v104))) gea::host::throwGetPropertyOfNullish<void>();
v106 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_2912((b0)), 718LL);
v107 = v103 + v106;
v108 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v108))) gea::host::throwGetPropertyOfNullish<void>();
v110 = gea_body_fn_decl_f9_2925((b0));
v111 = v107 + v110;
v112 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v112))) gea::host::throwGetPropertyOfNullish<void>();
v114 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_2938((b0), (0)), 2147483648LL);
v115 = v111 + v114;
v116 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v116))) gea::host::throwGetPropertyOfNullish<void>();
v118 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_2955((b0), (0)), 2147483648LL);
v119 = v115 + v118;
v120 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v120))) gea::host::throwGetPropertyOfNullish<void>();
v122 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_2972((b0), (0)), 2147483648LL);
v123 = v119 + v122;
v124 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v124))) gea::host::throwGetPropertyOfNullish<void>();
v126 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_2989((b0), (0)), 2147483648LL);
v127 = v123 + v126;
v128 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v128))) gea::host::throwGetPropertyOfNullish<void>();
v130 = gea_body_fn_decl_f9_3006((b0), (0));
v131 = v127 + v130;
v132 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v132))) gea::host::throwGetPropertyOfNullish<void>();
v134 = gea_body_fn_decl_f9_3023((b0), (0));
v135 = v131 + v134;
v136 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v136))) gea::host::throwGetPropertyOfNullish<void>();
v138 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3040((b0)), 1LL);
v139 = v135 + v138;
v140 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v140))) gea::host::throwGetPropertyOfNullish<void>();
v142 = gea_body_fn_decl_f9_3053((b0));
v143 = v139 + v142;
v144 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v144))) gea::host::throwGetPropertyOfNullish<void>();
v146 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3066((b0), (0)), 2147483648LL);
v147 = v143 + v146;
v148 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v148))) gea::host::throwGetPropertyOfNullish<void>();
v150 = gea_body_fn_decl_f9_3083((b0), (0));
v151 = v147 + v150;
v152 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v152))) gea::host::throwGetPropertyOfNullish<void>();
v154 = gea_body_fn_decl_f9_3100((b0), (0));
v155 = v151 + v154;
v156 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v156))) gea::host::throwGetPropertyOfNullish<void>();
v158 = gea_body_fn_decl_f9_3117((b0), (0));
v159 = v155 + v158;
v160 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v160))) gea::host::throwGetPropertyOfNullish<void>();
v162 = gea_body_fn_decl_f9_3134((b0), (0));
v163 = v159 + v162;
v164 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v164))) gea::host::throwGetPropertyOfNullish<void>();
v166 = gea_body_fn_decl_f9_3151((b0), (0));
v167 = v163 + v166;
v168 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v168))) gea::host::throwGetPropertyOfNullish<void>();
v170 = gea_body_fn_decl_f9_3168((b0), (0));
v171 = v167 + v170;
v172 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v172))) gea::host::throwGetPropertyOfNullish<void>();
v174 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3185((b0), (0)), 4294967295LL);
v175 = v171 + v174;
v176 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v176))) gea::host::throwGetPropertyOfNullish<void>();
v178 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3202((b0), (0)), 4294967295LL);
v179 = v175 + v178;
v180 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v180))) gea::host::throwGetPropertyOfNullish<void>();
v182 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3219((b0), (0)), 2147483648LL);
v183 = v179 + v182;
v184 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v184))) gea::host::throwGetPropertyOfNullish<void>();
v186 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3236((b0), (0)), 2147483648LL);
v187 = v183 + v186;
v188 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v188))) gea::host::throwGetPropertyOfNullish<void>();
v190 = gea_body_fn_decl_f9_3253((b0));
v191 = v187 + v190;
v192 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v192))) gea::host::throwGetPropertyOfNullish<void>();
v194 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3266((b0), (0)), 255LL);
v195 = v191 + v194;
v196 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v196))) gea::host::throwGetPropertyOfNullish<void>();
v198 = gea_body_fn_decl_f9_3283((b0), (0));
v199 = v195 + v198;
v200 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v200))) gea::host::throwGetPropertyOfNullish<void>();
v202 = gea_body_fn_decl_f9_3300((b0));
v203 = v199 + v202;
v204 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v204))) gea::host::throwGetPropertyOfNullish<void>();
v206 = gea_body_fn_decl_f9_3313((b0));
v207 = v203 + v206;
v208 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v208))) gea::host::throwGetPropertyOfNullish<void>();
v210 = gea_body_fn_decl_f9_3326((b0));
v211 = v207 + v210;
v212 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v212))) gea::host::throwGetPropertyOfNullish<void>();
v214 = gea_body_fn_decl_f9_3339((b0));
v215 = v211 + v214;
v216 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v216))) gea::host::throwGetPropertyOfNullish<void>();
v218 = gea_body_fn_decl_f9_3352((b0));
v219 = v215 + v218;
v220 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v220))) gea::host::throwGetPropertyOfNullish<void>();
v222 = gea_body_fn_decl_f9_3365((b0));
v223 = v219 + v222;
v224 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v224))) gea::host::throwGetPropertyOfNullish<void>();
v226 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3378((b0), (0)), 2LL);
v227 = v223 + v226;
v228 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v228))) gea::host::throwGetPropertyOfNullish<void>();
v230 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3395((b0), (0)), 255LL);
v231 = v227 + v230;
v232 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v232))) gea::host::throwGetPropertyOfNullish<void>();
v234 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_3412((b0), (0)), 1LL);
v235 = v231 + v234;
v236 = gea_global_decl_f9_2553;
if (!(static_cast<bool>(v236))) gea::host::throwGetPropertyOfNullish<void>();
v238 = gea::requireIntegralCallResult(gea_body_fn_decl_f9_2567((b0)), 1LL);
b1 = (v235 + v238);
gea::host::console::log(std::string(gea::host::console::inspect(static_cast<double>((b1)))));
}
block3:
return;
}
double gea_body_fn_decl_f9_2558() {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_178(v0));
}
double gea_body_fn_decl_f9_2567(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_230(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2580(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_279(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f9_2605(double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_330(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2)));
}
double gea_body_fn_decl_f9_2626(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_374(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2639(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_410(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2652(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_446(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f9_2677(double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_494(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2)));
}
double gea_body_fn_decl_f9_2698(double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_536(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2)));
}
double gea_body_fn_decl_f9_2719(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_578(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (gea_arg_5), (gea_arg_6), (gea_arg_7), (gea_arg_8)));
}
double gea_body_fn_decl_f9_2764(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_659(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_2781(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_750(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (gea_arg_5), (gea_arg_6), (gea_arg_7), (gea_arg_8), (gea_arg_9), (gea_arg_10)));
}
double gea_body_fn_decl_f9_2834(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_836(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2847(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_888(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2860(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_917(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2873(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_948(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2886(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_979(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2899(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1010(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2912(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1042(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2925(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1074(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_2938(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1105(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_2955(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1164(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_2972(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1223(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_2989(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1282(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3006(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1341(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3023(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1400(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3040(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1459(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_3053(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1492(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_3066(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1521(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3083(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1577(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3100(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1633(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3117(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1689(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3134(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1745(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3151(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1801(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3168(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1857(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3185(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1913(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3202(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_1969(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3219(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2025(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3236(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2081(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3253(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2137(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_3266(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2166(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3283(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2222(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3300(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2259(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_3313(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2288(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_3326(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2317(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_3339(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2346(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_3352(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2375(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_3365(double gea_arg_0) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2404(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f9_3378(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2433(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3395(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2470(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f9_3412(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f9_31> v0;
v0 = gea_global_decl_f9_2546;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f9_2507(v0, (gea_arg_0), (gea_arg_1)));
}
void gea_body_fn_decl_f3_208(const gea::Ref<gea_class_decl_f3_175>& gea_this, long long gea_arg_0, long long gea_arg_1) {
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
void gea_body_fn_decl_f3_261(const gea::Ref<gea_class_decl_f3_175>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3) {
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
void gea_body_fn_decl_f3_427(const gea::Ref<gea_class_decl_f3_175>& gea_this) {

gea_this->hasDirty = (0);
gea_this->isFull = (0);
gea_this->x0 = (0);
gea_this->y0 = (0);
gea_this->x1 = (0);
gea_this->y1 = (0);
return;
}
double gea_body_fn_decl_f3_474(const gea::Ref<gea_class_decl_f3_175>& gea_this) {
double v0;
if (!(((gea_this->hasDirty)) != 0LL)) goto block2;
v0 = ((gea_this->x1) - (gea_this->x0));
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f3_498(const gea::Ref<gea_class_decl_f3_175>& gea_this) {
long long v0;
if (!(((gea_this->hasDirty)) != 0LL)) goto block2;
v0 = ((gea_this->y1) - (gea_this->y0));
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
void gea_body_fn_decl_f5_111(const gea::Ref<gea_class_decl_f5_55>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5) {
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
void gea_body_fn_decl_f5_223(const gea::Ref<gea_class_decl_f5_55>& gea_this) {

gea_this->count = (0);
return;
}
double gea_body_fn_decl_f1_907(const gea::Ref<gea_class_decl_f1_654>& gea_this) {
double v0;
if (!((gea_this->hostSyncActive) != (0))) goto block2;
v0 = (gea_this->effectiveBpm);
goto block3;
block2:
v0 = (gea_this->internalBpm);
block3:
return v0;
}
double gea_body_fn_decl_f1_1601(const gea::Ref<gea_class_decl_f1_654>& gea_this) {

return (gea_this->activeLength);
}
long long gea_body_fn_decl_f1_1679(const gea::Ref<gea_class_decl_f1_654>& gea_this) {
long long v0;
if (!((gea_this->gridPage) == (1))) goto block2;
v0 = (16);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f1_1696(const gea::Ref<gea_class_decl_f1_654>& gea_this) {
double v0;
if (!((gea_this->stereoMode) == (3))) goto block2;
v0 = (gea_this->editingChannel);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f1_2296(const gea::Ref<gea_class_decl_f1_654>& gea_this, double gea_arg_0) {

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
void gea_body_fn_decl_f4_219(const gea::Ref<gea_class_decl_f4_97>& gea_this) {

gea_this->count = (0);
gea_this->textArenaUsed = (0);
return;
}
void gea_body_fn_decl_f4_238(const gea::Ref<gea_class_decl_f4_97>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, long long gea_arg_7, double gea_arg_8, long long gea_arg_9, double gea_arg_10, long long gea_arg_11) {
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
[[maybe_unused]] void gea_body_region_node_f6_SourceFile_0_module_body() {
double v3;
double v5;
gea_global_decl_f6_31 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f4_97>, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f6_31_thunk, nullptr});
gea_global_decl_f6_84 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f4_97>, double, double, double, double, std::string, double, double, double, gea::Optional<double>, gea::Optional<double>, gea::Optional<double>)>{&gea_body_fn_decl_f6_84_thunk, nullptr});
gea_global_decl_f6_182 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f4_97>, double, double, double, double, std::string, std::string, double, double, double, double, double, double, bool)>{&gea_body_fn_decl_f6_182_thunk, nullptr});
v3 = gea::host::Math::PI;
gea_global_decl_f6_12 = (gea::float64Product((0.75) * v3));
v5 = gea::host::Math::PI;
gea_global_decl_f6_23 = (gea::float64Product((1.5) * v5));
return;
}
gea::Ref<gea_class_decl_f1_654> gea_body_fn_decl_f9_100(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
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
return (((void)((nullptr)), gea::Ref<gea_class_decl_f1_654>{}));
}
gea::Ref<gea_class_decl_f4_97> gea_body_fn_decl_f9_139(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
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
return (((void)((nullptr)), gea::Ref<gea_class_decl_f4_97>{}));
}
long long gea_body_fn_decl_f9_230(const gea::Ref<gea_class_decl_f9_31>& gea_this, double gea_arg_0) {
long long b0;
b0 = (gea::bitwiseOr((gea_arg_0), (0)));
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
gea_this->states->setElementAtIndex((b0), (((void)((nullptr)), gea::Ref<gea_class_decl_f1_654>{})));
gea_this->buffers->setElementAtIndex((b0), (((void)((nullptr)), gea::Ref<gea_class_decl_f4_97>{})));
return (1);
}
block4:
return (0);
}
double gea_body_fn_decl_f3_16(double gea_arg_0) {

if (!((gea_arg_0) < (0))) goto block3;
return (0);
block3:
if (!((gea_arg_0) > (1))) goto block6;
return (1);
block6:
return (gea_arg_0);
}
double gea_body_fn_decl_f3_40(double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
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
bool gea_body_fn_decl_f3_70(double gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5) {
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
bool gea_body_fn_decl_f3_122(double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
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
[[maybe_unused]] void gea_body_region_node_f5_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f5_55>()> v0;
gea_global_decl_f5_10 = (1);
gea_global_decl_f5_16 = (2);
gea_global_decl_f5_22 = (3);
gea_global_decl_f5_28 = (4);
gea_global_decl_f5_34 = (5);
gea_global_decl_f5_40 = (6);
gea_global_decl_f5_46 = (7);
gea_global_decl_f5_52 = (128);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f5_55>()>{&gea_construct_decl_f5_55_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f5_55>()};
gea_global_decl_f5_55 = std::move(v0);
return;
}
[[maybe_unused]] void gea_body_region_node_f8_SourceFile_0_module_body() {

gea_global_decl_f8_882 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f8_882_thunk, nullptr});
gea_global_decl_f8_913 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f8_913_thunk, nullptr});
gea_global_decl_f8_9 = (900);
gea_global_decl_f8_15 = (420);
gea_global_decl_f8_45 = (54);
gea_global_decl_f8_51 = (216);
gea_global_decl_f8_57 = (12);
gea_global_decl_f8_63 = (26);
gea_global_decl_f8_69 = (30);
gea_global_decl_f8_75 = (246);
gea_global_decl_f8_81 = (12);
gea_global_decl_f8_87 = (184);
gea_global_decl_f8_93 = (30);
gea_global_decl_f8_99 = (434);
gea_global_decl_f8_105 = (12);
gea_global_decl_f8_111 = (26);
gea_global_decl_f8_117 = (30);
gea_global_decl_f8_123 = (492);
gea_global_decl_f8_129 = (12);
gea_global_decl_f8_135 = (54);
gea_global_decl_f8_141 = (30);
gea_global_decl_f8_147 = (550);
gea_global_decl_f8_153 = (12);
gea_global_decl_f8_159 = (54);
gea_global_decl_f8_165 = (30);
gea_global_decl_f8_171 = (616);
gea_global_decl_f8_177 = (12);
gea_global_decl_f8_183 = (86);
gea_global_decl_f8_189 = (30);
gea_global_decl_f8_195 = (710);
gea_global_decl_f8_201 = (12);
gea_global_decl_f8_207 = (54);
gea_global_decl_f8_213 = (30);
gea_global_decl_f8_219 = (776);
gea_global_decl_f8_225 = (12);
gea_global_decl_f8_231 = (104);
gea_global_decl_f8_237 = (30);
gea_global_decl_f8_243 = (20);
gea_global_decl_f8_249 = (66);
gea_global_decl_f8_255 = (248);
gea_global_decl_f8_261 = (140);
gea_global_decl_f8_267 = (176);
gea_global_decl_f8_273 = (76);
gea_global_decl_f8_279 = (80);
gea_global_decl_f8_285 = (24);
gea_global_decl_f8_291 = (34);
gea_global_decl_f8_297 = (106);
gea_global_decl_f8_303 = (112);
gea_global_decl_f8_309 = (40);
gea_global_decl_f8_315 = (154);
gea_global_decl_f8_321 = (106);
gea_global_decl_f8_327 = (102);
gea_global_decl_f8_333 = (40);
gea_global_decl_f8_339 = (154);
gea_global_decl_f8_345 = (160);
gea_global_decl_f8_351 = (28);
gea_global_decl_f8_357 = (28);
gea_global_decl_f8_363 = (186);
gea_global_decl_f8_369 = (160);
gea_global_decl_f8_375 = (36);
gea_global_decl_f8_381 = (28);
gea_global_decl_f8_387 = (226);
gea_global_decl_f8_393 = (160);
gea_global_decl_f8_399 = (28);
gea_global_decl_f8_405 = (28);
gea_global_decl_f8_411 = (282);
gea_global_decl_f8_417 = (66);
gea_global_decl_f8_423 = (598);
gea_global_decl_f8_429 = (140);
gea_global_decl_f8_435 = (146);
gea_global_decl_f8_441 = (28);
gea_global_decl_f8_447 = (38);
gea_global_decl_f8_453 = (357);
gea_global_decl_f8_459 = (507);
gea_global_decl_f8_465 = (657);
gea_global_decl_f8_471 = (807);
gea_global_decl_f8_477 = (20);
gea_global_decl_f8_483 = (218);
gea_global_decl_f8_489 = (860);
gea_global_decl_f8_495 = (186);
gea_global_decl_f8_501 = (336);
gea_global_decl_f8_507 = (224);
gea_global_decl_f8_513 = (56);
gea_global_decl_f8_519 = (20);
gea_global_decl_f8_525 = (396);
gea_global_decl_f8_531 = (224);
gea_global_decl_f8_537 = (56);
gea_global_decl_f8_543 = (20);
gea_global_decl_f8_549 = (462);
gea_global_decl_f8_555 = (224);
gea_global_decl_f8_561 = (30);
gea_global_decl_f8_567 = (20);
gea_global_decl_f8_573 = (496);
gea_global_decl_f8_579 = (224);
gea_global_decl_f8_585 = (30);
gea_global_decl_f8_591 = (20);
gea_global_decl_f8_597 = (540);
gea_global_decl_f8_603 = (224);
gea_global_decl_f8_609 = (128);
gea_global_decl_f8_615 = (20);
gea_global_decl_f8_621 = (678);
gea_global_decl_f8_627 = (224);
gea_global_decl_f8_633 = (104);
gea_global_decl_f8_639 = (20);
gea_global_decl_f8_645 = (34);
gea_global_decl_f8_651 = (256);
gea_global_decl_f8_657 = (44.5);
gea_global_decl_f8_663 = (8);
gea_global_decl_f8_669 = (52.5);
gea_global_decl_f8_675 = (98);
gea_global_decl_f8_681 = ((gea::float64Product((16) * (52.5))) - (8));
gea_global_decl_f8_693 = (98);
gea_global_decl_f8_699 = (34);
gea_global_decl_f8_705 = (374);
gea_global_decl_f8_711 = (560);
gea_global_decl_f8_717 = (10);
gea_global_decl_f8_723 = (620);
gea_global_decl_f8_729 = (372);
gea_global_decl_f8_735 = (246);
gea_global_decl_f8_747 = (0);
gea_global_decl_f8_753 = (1);
gea_global_decl_f8_759 = (2);
gea_global_decl_f8_765 = (3);
gea_global_decl_f8_771 = (4);
gea_global_decl_f8_777 = (5);
gea_global_decl_f8_783 = (6);
gea_global_decl_f8_789 = (7);
gea_global_decl_f8_795 = (8);
gea_global_decl_f8_801 = (9);
gea_global_decl_f8_807 = (10);
gea_global_decl_f8_813 = (11);
gea_global_decl_f8_819 = (12);
gea_global_decl_f8_825 = (13);
gea_global_decl_f8_831 = (14);
gea_global_decl_f8_837 = (15);
gea_global_decl_f8_843 = (16);
gea_global_decl_f8_849 = (17);
gea_global_decl_f8_855 = (18);
gea_global_decl_f8_861 = (100);
gea_global_decl_f8_867 = (200);
gea_global_decl_f8_873 = (300);
gea_global_decl_f8_879 = (400);
return;
}
long long gea_body_fn_decl_f8_882(long long gea_arg_0) {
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
double gea_body_fn_decl_f8_913(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
return ((34) + (gea::float64Product((b0) * (52.5))));
}
[[maybe_unused]] void gea_body_region_node_f1_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f1_654>()> v5;
gea_global_decl_f1_259 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f1_259_thunk, nullptr});
gea_global_decl_f1_367 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f1_367_thunk, nullptr});
gea_global_decl_f1_419 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f1_419_thunk, nullptr});
gea_global_decl_f1_457 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f1_457_thunk, nullptr});
gea_global_decl_f1_495 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f1_495_thunk, nullptr});
gea_global_decl_f1_64 = (100);
gea_global_decl_f1_70 = (101);
gea_global_decl_f1_76 = (102);
gea_global_decl_f1_82 = (103);
gea_global_decl_f1_88 = (104);
gea_global_decl_f1_94 = (105);
gea_global_decl_f1_112 = (108);
gea_global_decl_f1_118 = (109);
gea_global_decl_f1_124 = (110);
gea_global_decl_f1_130 = (111);
gea_global_decl_f1_142 = (113);
gea_global_decl_f1_154 = (115);
gea_global_decl_f1_160 = (116);
gea_global_decl_f1_166 = (117);
gea_global_decl_f1_172 = (118);
gea_global_decl_f1_178 = (0);
gea_global_decl_f1_184 = (1);
gea_global_decl_f1_190 = (2);
gea_global_decl_f1_196 = (3);
gea_global_decl_f1_202 = (32);
gea_global_decl_f1_208 = (16);
gea_global_decl_f1_214 = (16);
gea_global_decl_f1_220 = (14);
gea_global_decl_f1_226 = (6);
gea_global_decl_f1_232 = (4);
gea_global_decl_f1_238 = (4);
gea_global_decl_f1_244 = (0.94);
gea_global_decl_f1_250 = (0.25);
gea_global_decl_f1_256 = (0.4);
v5 = gea::ConstructorObject<gea::Ref<gea_class_decl_f1_654>()>{&gea_construct_decl_f1_654_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f1_654>()};
gea_global_decl_f1_654 = std::move(v5);
return;
}
std::string gea_body_fn_decl_f1_259(double gea_arg_0) {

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
std::string gea_body_fn_decl_f1_367(double gea_arg_0) {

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
std::string gea_body_fn_decl_f1_419(double gea_arg_0) {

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
std::string gea_body_fn_decl_f1_457(double gea_arg_0) {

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
std::string gea_body_fn_decl_f1_495(double gea_arg_0) {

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
long long gea_body_fn_decl_f1_966(const gea::Ref<gea_class_decl_f1_654>& , double gea_arg_0, double gea_arg_1, long long gea_arg_2) {
long long v0;
long long b0;
b0 = gea_arg_2;
if (!((gea_arg_0) != (0))) goto block2;
v0 = (1);
goto block3;
block2:
v0 = (0);
block3:
{
long long v1;
long long b1;
b1 = v0;
if (!((gea_arg_1) != (0))) goto block5;
v1 = (1);
goto block6;
block5:
v1 = (0);
block6:
{
long long b2;
b2 = v1;
return (((((b1) * (2)) + (b2)) * (32)) + (b0));
}
}
}
[[maybe_unused]] void gea_body_region_node_f7_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f7_329>()> v1;
gea_global_decl_f7_292 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f7_292_thunk, nullptr});
gea_global_decl_f7_289 = (100);
v1 = gea::ConstructorObject<gea::Ref<gea_class_decl_f7_329>()>{&gea_construct_decl_f7_329_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f7_329>()};
gea_global_decl_f7_329 = std::move(v1);
return;
}
long long gea_body_fn_decl_f7_292(double gea_arg_0) {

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
[[maybe_unused]] void gea_body_region_node_f4_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f4_97>()> v0;
gea_global_decl_f4_4 = (1);
gea_global_decl_f4_10 = (2);
gea_global_decl_f4_22 = (4);
gea_global_decl_f4_28 = (5);
gea_global_decl_f4_34 = (6);
gea_global_decl_f4_40 = (7);
gea_global_decl_f4_46 = (8);
gea_global_decl_f4_52 = (9);
gea_global_decl_f4_58 = (10);
gea_global_decl_f4_64 = (11);
gea_global_decl_f4_70 = (0);
gea_global_decl_f4_76 = (1);
gea_global_decl_f4_82 = (2);
gea_global_decl_f4_88 = (1024);
gea_global_decl_f4_94 = (8192);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f4_97>()>{&gea_construct_decl_f4_97_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f4_97>()};
gea_global_decl_f4_97 = std::move(v0);
return;
}
[[maybe_unused]] void gea_body_region_node_f11_SourceFile_0_module_body() {

gea_global_decl_f11_4 = (269687295);
gea_global_decl_f11_10 = (387720447);
gea_global_decl_f11_16 = (320282623);
gea_global_decl_f11_22 = (707936511);
gea_global_decl_f11_28 = (202315007);
gea_global_decl_f11_34 = (573126399);
gea_global_decl_f11_40 = (4025744127);
gea_global_decl_f11_46 = (2594617599);
gea_global_decl_f11_52 = (1685095679);
gea_global_decl_f11_58 = (4120775679);
gea_global_decl_f11_64 = (1547438847);
gea_global_decl_f11_70 = (584314623);
gea_global_decl_f11_76 = (239555839);
gea_global_decl_f11_82 = (886282751);
gea_global_decl_f11_88 = (4097793791);
gea_global_decl_f11_94 = (2810968831);
gea_global_decl_f11_100 = (556283135);
gea_global_decl_f11_106 = (960780287);
gea_global_decl_f11_112 = (674316543);
gea_global_decl_f11_118 = (455159039);
gea_global_decl_f11_124 = (724845823);
gea_global_decl_f11_130 = (723785471);
gea_global_decl_f11_136 = (3648456447);
gea_global_decl_f11_142 = (4120775679);
gea_global_decl_f11_148 = (303439615);
gea_global_decl_f11_154 = (505688319);
gea_global_decl_f11_160 = (951974143);
gea_global_decl_f11_166 = (505754367);
return;
}
[[maybe_unused]] void gea_body_region_node_f3_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f3_175>()> v4;
gea_global_decl_f3_16 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_16_thunk, nullptr});
gea_global_decl_f3_40 = (gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f3_40_thunk, nullptr});
gea_global_decl_f3_70 = (gea::CallableObject<bool(double, double, double, double, double, double)>{&gea_body_fn_decl_f3_70_thunk, nullptr});
gea_global_decl_f3_122 = (gea::CallableObject<bool(double, double, double, double, double)>{&gea_body_fn_decl_f3_122_thunk, nullptr});
v4 = gea::ConstructorObject<gea::Ref<gea_class_decl_f3_175>()>{&gea_construct_decl_f3_175_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f3_175>()};
gea_global_decl_f3_175 = std::move(v4);
return;
}
[[maybe_unused]] void gea_body_region_node_f0_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f0_388>()> v1;
gea_global_decl_f0_337 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f0_337_thunk, nullptr});
v1 = gea::ConstructorObject<gea::Ref<gea_class_decl_f0_388>()>{&gea_construct_decl_f0_388_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f0_388>()};
gea_global_decl_f0_388 = std::move(v1);
return;
}
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f1_654>>> gea_body_fn_decl_f9_34(const gea::Ref<gea_class_decl_f9_31>& ) {

return (gea::makeRef<gea::ArrayObject<gea::Ref<gea_class_decl_f1_654>>>());
}
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f4_97>>> gea_body_fn_decl_f9_45(const gea::Ref<gea_class_decl_f9_31>& ) {

return (gea::makeRef<gea::ArrayObject<gea::Ref<gea_class_decl_f4_97>>>());
}
long long gea_body_fn_decl_f1_767(const gea::Ref<gea_class_decl_f1_654>& ) {

return (-(1));
}
long long gea_body_fn_decl_f1_848(const gea::Ref<gea_class_decl_f1_654>& ) {

return (-(1));
}
long long gea_body_fn_decl_f3_178(const gea::Ref<gea_class_decl_f3_175>& ) {

return (1);
}
long long gea_body_fn_decl_f3_183(const gea::Ref<gea_class_decl_f3_175>& ) {

return (1);
}
long long gea_body_fn_decl_f3_188(const gea::Ref<gea_class_decl_f3_175>& ) {

return (0);
}
long long gea_body_fn_decl_f3_193(const gea::Ref<gea_class_decl_f3_175>& ) {

return (0);
}
long long gea_body_fn_decl_f3_198(const gea::Ref<gea_class_decl_f3_175>& ) {

return (900);
}
long long gea_body_fn_decl_f3_203(const gea::Ref<gea_class_decl_f3_175>& ) {

return (420);
}
long long gea_body_fn_decl_f5_58(const gea::Ref<gea_class_decl_f5_55>& ) {

return (0);
}
long long gea_body_fn_decl_f1_657(const gea::Ref<gea_class_decl_f1_654>& ) {

return (1);
}
double gea_body_fn_decl_f1_662(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0.7171717);
}
long long gea_body_fn_decl_f1_667(const gea::Ref<gea_class_decl_f1_654>& ) {

return (1);
}
long long gea_body_fn_decl_f1_672(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_677(const gea::Ref<gea_class_decl_f1_654>& ) {

return (122);
}
long long gea_body_fn_decl_f1_682(const gea::Ref<gea_class_decl_f1_654>& ) {

return (122);
}
long long gea_body_fn_decl_f1_687(const gea::Ref<gea_class_decl_f1_654>& ) {

return (1);
}
long long gea_body_fn_decl_f1_692(const gea::Ref<gea_class_decl_f1_654>& ) {

return (4);
}
long long gea_body_fn_decl_f1_697(const gea::Ref<gea_class_decl_f1_654>& ) {

return (16);
}
long long gea_body_fn_decl_f1_702(const gea::Ref<gea_class_decl_f1_654>& ) {

return (1);
}
long long gea_body_fn_decl_f1_707(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_712(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_717(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_722(const gea::Ref<gea_class_decl_f1_654>& ) {

return (1);
}
long long gea_body_fn_decl_f1_727(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_732(const gea::Ref<gea_class_decl_f1_654>& ) {

return (2);
}
long long gea_body_fn_decl_f1_737(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_742(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_747(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_752(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_757(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_762(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_773(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_778(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_783(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_788(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_854(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_859(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_864(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_869(const gea::Ref<gea_class_decl_f1_654>& ) {

return (0);
}
long long gea_body_fn_decl_f1_890(const gea::Ref<gea_class_decl_f1_654>& ) {

return (1);
}
long long gea_body_fn_decl_f1_895(const gea::Ref<gea_class_decl_f1_654>& ) {

return (1);
}
long long gea_body_fn_decl_f4_100(const gea::Ref<gea_class_decl_f4_97>& ) {

return (1024);
}
long long gea_body_fn_decl_f4_105(const gea::Ref<gea_class_decl_f4_97>& ) {

return (0);
}
long long gea_body_fn_decl_f4_214(const gea::Ref<gea_class_decl_f4_97>& ) {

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
gea_body_region_node_f3_SourceFile_0_module_body();
gea_body_region_node_f5_SourceFile_0_module_body();
gea_body_region_node_f8_SourceFile_0_module_body();
gea_body_region_node_f1_SourceFile_0_module_body();
gea_body_region_node_f7_SourceFile_0_module_body();
gea_body_region_node_f4_SourceFile_0_module_body();
gea_body_region_node_f6_SourceFile_0_module_body();
gea_body_region_node_f11_SourceFile_0_module_body();
gea_body_region_node_f0_SourceFile_0_module_body();
gea_body_region_node_f9_SourceFile_0_module_body();
gea::detail::drainPromiseJobs();
}
