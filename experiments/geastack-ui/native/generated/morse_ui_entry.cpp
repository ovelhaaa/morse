#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include "gea_runtime.h"
struct gea_native_protocol_Console_v1;
struct gea_native_protocol_Float64ArrayConstructor_v1;
struct gea_native_protocol_Int32ArrayConstructor_v1;
struct gea_native_protocol_Math_v1;
extern gea::NativeHandle<gea_native_protocol_Console_v1> console;
namespace {
struct gea_class_decl_f1_97;
struct gea_class_decl_f4_43;
struct gea_class_decl_f5_97;
struct gea_record_type_296;
struct gea_record_type_298;
}  // namespace
namespace gea::detail {
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f1_97> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f4_43> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f5_97> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_record_type_296> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_record_type_298> = true;
}  // namespace gea::detail
namespace {
struct gea_class_decl_f1_97;
struct gea_class_decl_f4_43;
struct gea_class_decl_f5_97;
struct gea_record_type_296;
struct gea_record_type_298;
struct gea_class_decl_f1_97 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  double bpm;
  long long divisionIndex;
  double depth;
  double gate;
  double mix;
  double swing;
  long long selectedBank;
  long long bypass;
  long long playheadStep;
  long long activeLengthA;
  long long activeLengthB;
  gea::Ref<gea::TypedArray<int32_t>> stepModeA;
  gea::Ref<gea::TypedArray<int32_t>> stepTieA;
  gea::Ref<gea::TypedArray<int32_t>> stepStaccatoA;
  gea::Ref<gea::TypedArray<int32_t>> stepModeB;
  gea::Ref<gea::TypedArray<int32_t>> stepTieB;
  gea::Ref<gea::TypedArray<int32_t>> stepStaccatoB;
  long long activeDragKnob;
  double dragStartY;
  double dragStartValue;
  long long hoverTarget;
  long long dirty;
  long long revision;
  long long lastChangedParam;
  double lastChangedValue;
  static inline bool gea_present_bpm = true;
  static inline bool gea_present_divisionIndex = true;
  static inline bool gea_present_depth = true;
  static inline bool gea_present_gate = true;
  static inline bool gea_present_mix = true;
  static inline bool gea_present_swing = true;
  static inline bool gea_present_selectedBank = true;
  static inline bool gea_present_bypass = true;
  static inline bool gea_present_playheadStep = true;
  static inline bool gea_present_activeLengthA = true;
  static inline bool gea_present_activeLengthB = true;
  static inline bool gea_present_stepModeA = true;
  static inline bool gea_present_stepTieA = true;
  static inline bool gea_present_stepStaccatoA = true;
  static inline bool gea_present_stepModeB = true;
  static inline bool gea_present_stepTieB = true;
  static inline bool gea_present_stepStaccatoB = true;
  static inline bool gea_present_activeDragKnob = true;
  static inline bool gea_present_dragStartY = true;
  static inline bool gea_present_dragStartValue = true;
  static inline bool gea_present_hoverTarget = true;
  static inline bool gea_present_dirty = true;
  static inline bool gea_present_revision = true;
  static inline bool gea_present_lastChangedParam = true;
  static inline bool gea_present_lastChangedValue = true;
  static inline gea::NativeIndexAttributes gea_attributes_bpm;
  static inline gea::NativeIndexAttributes gea_attributes_divisionIndex;
  static inline gea::NativeIndexAttributes gea_attributes_depth;
  static inline gea::NativeIndexAttributes gea_attributes_gate;
  static inline gea::NativeIndexAttributes gea_attributes_mix;
  static inline gea::NativeIndexAttributes gea_attributes_swing;
  static inline gea::NativeIndexAttributes gea_attributes_selectedBank;
  static inline gea::NativeIndexAttributes gea_attributes_bypass;
  static inline gea::NativeIndexAttributes gea_attributes_playheadStep;
  static inline gea::NativeIndexAttributes gea_attributes_activeLengthA;
  static inline gea::NativeIndexAttributes gea_attributes_activeLengthB;
  static inline gea::NativeIndexAttributes gea_attributes_stepModeA;
  static inline gea::NativeIndexAttributes gea_attributes_stepTieA;
  static inline gea::NativeIndexAttributes gea_attributes_stepStaccatoA;
  static inline gea::NativeIndexAttributes gea_attributes_stepModeB;
  static inline gea::NativeIndexAttributes gea_attributes_stepTieB;
  static inline gea::NativeIndexAttributes gea_attributes_stepStaccatoB;
  static inline gea::NativeIndexAttributes gea_attributes_activeDragKnob;
  static inline gea::NativeIndexAttributes gea_attributes_dragStartY;
  static inline gea::NativeIndexAttributes gea_attributes_dragStartValue;
  static inline gea::NativeIndexAttributes gea_attributes_hoverTarget;
  static inline gea::NativeIndexAttributes gea_attributes_dirty;
  static inline gea::NativeIndexAttributes gea_attributes_revision;
  static inline gea::NativeIndexAttributes gea_attributes_lastChangedParam;
  static inline gea::NativeIndexAttributes gea_attributes_lastChangedValue;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f1_97& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(bpm)>::supported || gea::detail::TraceEdges<decltype(divisionIndex)>::supported || gea::detail::TraceEdges<decltype(depth)>::supported || gea::detail::TraceEdges<decltype(gate)>::supported || gea::detail::TraceEdges<decltype(mix)>::supported || gea::detail::TraceEdges<decltype(swing)>::supported || gea::detail::TraceEdges<decltype(selectedBank)>::supported || gea::detail::TraceEdges<decltype(bypass)>::supported || gea::detail::TraceEdges<decltype(playheadStep)>::supported || gea::detail::TraceEdges<decltype(activeLengthA)>::supported || gea::detail::TraceEdges<decltype(activeLengthB)>::supported || gea::detail::TraceEdges<decltype(stepModeA)>::supported || gea::detail::TraceEdges<decltype(stepTieA)>::supported || gea::detail::TraceEdges<decltype(stepStaccatoA)>::supported || gea::detail::TraceEdges<decltype(stepModeB)>::supported || gea::detail::TraceEdges<decltype(stepTieB)>::supported || gea::detail::TraceEdges<decltype(stepStaccatoB)>::supported || gea::detail::TraceEdges<decltype(activeDragKnob)>::supported || gea::detail::TraceEdges<decltype(dragStartY)>::supported || gea::detail::TraceEdges<decltype(dragStartValue)>::supported || gea::detail::TraceEdges<decltype(hoverTarget)>::supported || gea::detail::TraceEdges<decltype(dirty)>::supported || gea::detail::TraceEdges<decltype(revision)>::supported || gea::detail::TraceEdges<decltype(lastChangedParam)>::supported || gea::detail::TraceEdges<decltype(lastChangedValue)>::supported> {
    gea::detail::traceRefs(value.bpm, visitor);
    gea::detail::traceRefs(value.divisionIndex, visitor);
    gea::detail::traceRefs(value.depth, visitor);
    gea::detail::traceRefs(value.gate, visitor);
    gea::detail::traceRefs(value.mix, visitor);
    gea::detail::traceRefs(value.swing, visitor);
    gea::detail::traceRefs(value.selectedBank, visitor);
    gea::detail::traceRefs(value.bypass, visitor);
    gea::detail::traceRefs(value.playheadStep, visitor);
    gea::detail::traceRefs(value.activeLengthA, visitor);
    gea::detail::traceRefs(value.activeLengthB, visitor);
    gea::detail::traceRefs(value.stepModeA, visitor);
    gea::detail::traceRefs(value.stepTieA, visitor);
    gea::detail::traceRefs(value.stepStaccatoA, visitor);
    gea::detail::traceRefs(value.stepModeB, visitor);
    gea::detail::traceRefs(value.stepTieB, visitor);
    gea::detail::traceRefs(value.stepStaccatoB, visitor);
    gea::detail::traceRefs(value.activeDragKnob, visitor);
    gea::detail::traceRefs(value.dragStartY, visitor);
    gea::detail::traceRefs(value.dragStartValue, visitor);
    gea::detail::traceRefs(value.hoverTarget, visitor);
    gea::detail::traceRefs(value.dirty, visitor);
    gea::detail::traceRefs(value.revision, visitor);
    gea::detail::traceRefs(value.lastChangedParam, visitor);
    gea::detail::traceRefs(value.lastChangedValue, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_class_decl_f1_97> gea_stringFieldMetadata[] = {
    {"bpm", &gea_class_decl_f1_97::gea_present_bpm, &gea_class_decl_f1_97::gea_attributes_bpm},
    {"divisionIndex", &gea_class_decl_f1_97::gea_present_divisionIndex, &gea_class_decl_f1_97::gea_attributes_divisionIndex},
    {"depth", &gea_class_decl_f1_97::gea_present_depth, &gea_class_decl_f1_97::gea_attributes_depth},
    {"gate", &gea_class_decl_f1_97::gea_present_gate, &gea_class_decl_f1_97::gea_attributes_gate},
    {"mix", &gea_class_decl_f1_97::gea_present_mix, &gea_class_decl_f1_97::gea_attributes_mix},
    {"swing", &gea_class_decl_f1_97::gea_present_swing, &gea_class_decl_f1_97::gea_attributes_swing},
    {"selectedBank", &gea_class_decl_f1_97::gea_present_selectedBank, &gea_class_decl_f1_97::gea_attributes_selectedBank},
    {"bypass", &gea_class_decl_f1_97::gea_present_bypass, &gea_class_decl_f1_97::gea_attributes_bypass},
    {"playheadStep", &gea_class_decl_f1_97::gea_present_playheadStep, &gea_class_decl_f1_97::gea_attributes_playheadStep},
    {"activeLengthA", &gea_class_decl_f1_97::gea_present_activeLengthA, &gea_class_decl_f1_97::gea_attributes_activeLengthA},
    {"activeLengthB", &gea_class_decl_f1_97::gea_present_activeLengthB, &gea_class_decl_f1_97::gea_attributes_activeLengthB},
    {"stepModeA", &gea_class_decl_f1_97::gea_present_stepModeA, &gea_class_decl_f1_97::gea_attributes_stepModeA},
    {"stepTieA", &gea_class_decl_f1_97::gea_present_stepTieA, &gea_class_decl_f1_97::gea_attributes_stepTieA},
    {"stepStaccatoA", &gea_class_decl_f1_97::gea_present_stepStaccatoA, &gea_class_decl_f1_97::gea_attributes_stepStaccatoA},
    {"stepModeB", &gea_class_decl_f1_97::gea_present_stepModeB, &gea_class_decl_f1_97::gea_attributes_stepModeB},
    {"stepTieB", &gea_class_decl_f1_97::gea_present_stepTieB, &gea_class_decl_f1_97::gea_attributes_stepTieB},
    {"stepStaccatoB", &gea_class_decl_f1_97::gea_present_stepStaccatoB, &gea_class_decl_f1_97::gea_attributes_stepStaccatoB},
    {"activeDragKnob", &gea_class_decl_f1_97::gea_present_activeDragKnob, &gea_class_decl_f1_97::gea_attributes_activeDragKnob},
    {"dragStartY", &gea_class_decl_f1_97::gea_present_dragStartY, &gea_class_decl_f1_97::gea_attributes_dragStartY},
    {"dragStartValue", &gea_class_decl_f1_97::gea_present_dragStartValue, &gea_class_decl_f1_97::gea_attributes_dragStartValue},
    {"hoverTarget", &gea_class_decl_f1_97::gea_present_hoverTarget, &gea_class_decl_f1_97::gea_attributes_hoverTarget},
    {"dirty", &gea_class_decl_f1_97::gea_present_dirty, &gea_class_decl_f1_97::gea_attributes_dirty},
    {"revision", &gea_class_decl_f1_97::gea_present_revision, &gea_class_decl_f1_97::gea_attributes_revision},
    {"lastChangedParam", &gea_class_decl_f1_97::gea_present_lastChangedParam, &gea_class_decl_f1_97::gea_attributes_lastChangedParam},
    {"lastChangedValue", &gea_class_decl_f1_97::gea_present_lastChangedValue, &gea_class_decl_f1_97::gea_attributes_lastChangedValue},
  };
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("bpm", self.gea_present_bpm, self.gea_attributes_bpm)
      || visit("divisionIndex", self.gea_present_divisionIndex, self.gea_attributes_divisionIndex)
      || visit("depth", self.gea_present_depth, self.gea_attributes_depth)
      || visit("gate", self.gea_present_gate, self.gea_attributes_gate)
      || visit("mix", self.gea_present_mix, self.gea_attributes_mix)
      || visit("swing", self.gea_present_swing, self.gea_attributes_swing)
      || visit("selectedBank", self.gea_present_selectedBank, self.gea_attributes_selectedBank)
      || visit("bypass", self.gea_present_bypass, self.gea_attributes_bypass)
      || visit("playheadStep", self.gea_present_playheadStep, self.gea_attributes_playheadStep)
      || visit("activeLengthA", self.gea_present_activeLengthA, self.gea_attributes_activeLengthA)
      || visit("activeLengthB", self.gea_present_activeLengthB, self.gea_attributes_activeLengthB)
      || visit("stepModeA", self.gea_present_stepModeA, self.gea_attributes_stepModeA)
      || visit("stepTieA", self.gea_present_stepTieA, self.gea_attributes_stepTieA)
      || visit("stepStaccatoA", self.gea_present_stepStaccatoA, self.gea_attributes_stepStaccatoA)
      || visit("stepModeB", self.gea_present_stepModeB, self.gea_attributes_stepModeB)
      || visit("stepTieB", self.gea_present_stepTieB, self.gea_attributes_stepTieB)
      || visit("stepStaccatoB", self.gea_present_stepStaccatoB, self.gea_attributes_stepStaccatoB)
      || visit("activeDragKnob", self.gea_present_activeDragKnob, self.gea_attributes_activeDragKnob)
      || visit("dragStartY", self.gea_present_dragStartY, self.gea_attributes_dragStartY)
      || visit("dragStartValue", self.gea_present_dragStartValue, self.gea_attributes_dragStartValue)
      || visit("hoverTarget", self.gea_present_hoverTarget, self.gea_attributes_hoverTarget)
      || visit("dirty", self.gea_present_dirty, self.gea_attributes_dirty)
      || visit("revision", self.gea_present_revision, self.gea_attributes_revision)
      || visit("lastChangedParam", self.gea_present_lastChangedParam, self.gea_attributes_lastChangedParam)
      || visit("lastChangedValue", self.gea_present_lastChangedValue, self.gea_attributes_lastChangedValue);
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
struct gea_class_decl_f4_43 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  gea::Ref<gea_class_decl_f1_97> state{gea::Ref<gea_class_decl_f1_97>::undefined()};
  gea::Ref<gea_class_decl_f5_97> commands{gea::Ref<gea_class_decl_f5_97>::undefined()};
  static inline bool gea_present_state = true;
  static inline bool gea_present_commands = true;
  static inline gea::NativeIndexAttributes gea_attributes_state;
  static inline gea::NativeIndexAttributes gea_attributes_commands;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f4_43& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(state)>::supported || gea::detail::TraceEdges<decltype(commands)>::supported> {
    gea::detail::traceRefs(value.state, visitor);
    gea::detail::traceRefs(value.commands, visitor);
    return {};
  }
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("state", self.gea_present_state, self.gea_attributes_state)
      || visit("commands", self.gea_present_commands, self.gea_attributes_commands);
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
struct gea_class_decl_f5_97 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  long long count;
  double textLen;
  gea::Ref<gea::TypedArray<int32_t>> opcodes;
  gea::Ref<gea::TypedArray<double>> colors;
  gea::Ref<gea::TypedArray<double>> params;
  gea::Ref<gea::TypedArray<int32_t>> textArena;
  static inline bool gea_present_count = true;
  static inline bool gea_present_textLen = true;
  static inline bool gea_present_opcodes = true;
  static inline bool gea_present_colors = true;
  static inline bool gea_present_params = true;
  static inline bool gea_present_textArena = true;
  static inline gea::NativeIndexAttributes gea_attributes_count;
  static inline gea::NativeIndexAttributes gea_attributes_textLen;
  static inline gea::NativeIndexAttributes gea_attributes_opcodes;
  static inline gea::NativeIndexAttributes gea_attributes_colors;
  static inline gea::NativeIndexAttributes gea_attributes_params;
  static inline gea::NativeIndexAttributes gea_attributes_textArena;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f5_97& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(count)>::supported || gea::detail::TraceEdges<decltype(textLen)>::supported || gea::detail::TraceEdges<decltype(opcodes)>::supported || gea::detail::TraceEdges<decltype(colors)>::supported || gea::detail::TraceEdges<decltype(params)>::supported || gea::detail::TraceEdges<decltype(textArena)>::supported> {
    gea::detail::traceRefs(value.count, visitor);
    gea::detail::traceRefs(value.textLen, visitor);
    gea::detail::traceRefs(value.opcodes, visitor);
    gea::detail::traceRefs(value.colors, visitor);
    gea::detail::traceRefs(value.params, visitor);
    gea::detail::traceRefs(value.textArena, visitor);
    return {};
  }
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("count", self.gea_present_count, self.gea_attributes_count)
      || visit("textLen", self.gea_present_textLen, self.gea_attributes_textLen)
      || visit("opcodes", self.gea_present_opcodes, self.gea_attributes_opcodes)
      || visit("colors", self.gea_present_colors, self.gea_attributes_colors)
      || visit("params", self.gea_present_params, self.gea_attributes_params)
      || visit("textArena", self.gea_present_textArena, self.gea_attributes_textArena);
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
    if (gea_present_textLen) gea_declared.push_back(gea::PropertyKey::string("textLen"));
    if (gea_present_opcodes) gea_declared.push_back(gea::PropertyKey::string("opcodes"));
    if (gea_present_colors) gea_declared.push_back(gea::PropertyKey::string("colors"));
    if (gea_present_params) gea_declared.push_back(gea::PropertyKey::string("params"));
    if (gea_present_textArena) gea_declared.push_back(gea::PropertyKey::string("textArena"));
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
  }
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    if (gea_present_count && gea_attributes_count.enumerable) gea_out.push_back("count");
    if (gea_present_textLen && gea_attributes_textLen.enumerable) gea_out.push_back("textLen");
    if (gea_present_opcodes && gea_attributes_opcodes.enumerable) gea_out.push_back("opcodes");
    if (gea_present_colors && gea_attributes_colors.enumerable) gea_out.push_back("colors");
    if (gea_present_params && gea_attributes_params.enumerable) gea_out.push_back("params");
    if (gea_present_textArena && gea_attributes_textArena.enumerable) gea_out.push_back("textArena");
    return true;
  }
};
struct gea_record_type_296 final {
  gea::CallableObject<double()> baseWidth;
  gea::CallableObject<double()> baseHeight;
  gea::CallableObject<gea::Ref<gea_class_decl_f4_43>()> createSlot;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> renderFrame;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getCommandCount;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> getCommandOpcode;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> getCommandColor;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double)> getCommandParam;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getTextArenaLength;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> getTextArenaChar;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double, double)> pointerDown;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double)> pointerMove;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> pointerUp;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double, double)> wheel;
  gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> setBpm;
  gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> setDivision;
  gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double, double)> setKnob;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> getKnob;
  gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> setBank;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getBank;
  gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> setBypass;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getBypass;
  gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> setPlayhead;
  gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> setActiveLength;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getActiveLength;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> getStepMode;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> getStepTie;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> getStepStaccato;
  gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double, double, double, double)> setStepState;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getDirty;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getRevision;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getLastChangedParam;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getLastChangedValue;
  gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> getDivision;
  static inline bool gea_present_baseWidth = true;
  static inline bool gea_present_baseHeight = true;
  static inline bool gea_present_createSlot = true;
  static inline bool gea_present_renderFrame = true;
  static inline bool gea_present_getCommandCount = true;
  static inline bool gea_present_getCommandOpcode = true;
  static inline bool gea_present_getCommandColor = true;
  static inline bool gea_present_getCommandParam = true;
  static inline bool gea_present_getTextArenaLength = true;
  static inline bool gea_present_getTextArenaChar = true;
  static inline bool gea_present_pointerDown = true;
  static inline bool gea_present_pointerMove = true;
  static inline bool gea_present_pointerUp = true;
  static inline bool gea_present_wheel = true;
  static inline bool gea_present_setBpm = true;
  static inline bool gea_present_setDivision = true;
  static inline bool gea_present_setKnob = true;
  static inline bool gea_present_getKnob = true;
  static inline bool gea_present_setBank = true;
  static inline bool gea_present_getBank = true;
  static inline bool gea_present_setBypass = true;
  static inline bool gea_present_getBypass = true;
  static inline bool gea_present_setPlayhead = true;
  static inline bool gea_present_setActiveLength = true;
  static inline bool gea_present_getActiveLength = true;
  static inline bool gea_present_getStepMode = true;
  static inline bool gea_present_getStepTie = true;
  static inline bool gea_present_getStepStaccato = true;
  static inline bool gea_present_setStepState = true;
  static inline bool gea_present_getDirty = true;
  static inline bool gea_present_getRevision = true;
  static inline bool gea_present_getLastChangedParam = true;
  static inline bool gea_present_getLastChangedValue = true;
  static inline bool gea_present_getDivision = true;
  static inline gea::NativeIndexAttributes gea_attributes_baseWidth;
  static inline gea::NativeIndexAttributes gea_attributes_baseHeight;
  static inline gea::NativeIndexAttributes gea_attributes_createSlot;
  static inline gea::NativeIndexAttributes gea_attributes_renderFrame;
  static inline gea::NativeIndexAttributes gea_attributes_getCommandCount;
  static inline gea::NativeIndexAttributes gea_attributes_getCommandOpcode;
  static inline gea::NativeIndexAttributes gea_attributes_getCommandColor;
  static inline gea::NativeIndexAttributes gea_attributes_getCommandParam;
  static inline gea::NativeIndexAttributes gea_attributes_getTextArenaLength;
  static inline gea::NativeIndexAttributes gea_attributes_getTextArenaChar;
  static inline gea::NativeIndexAttributes gea_attributes_pointerDown;
  static inline gea::NativeIndexAttributes gea_attributes_pointerMove;
  static inline gea::NativeIndexAttributes gea_attributes_pointerUp;
  static inline gea::NativeIndexAttributes gea_attributes_wheel;
  static inline gea::NativeIndexAttributes gea_attributes_setBpm;
  static inline gea::NativeIndexAttributes gea_attributes_setDivision;
  static inline gea::NativeIndexAttributes gea_attributes_setKnob;
  static inline gea::NativeIndexAttributes gea_attributes_getKnob;
  static inline gea::NativeIndexAttributes gea_attributes_setBank;
  static inline gea::NativeIndexAttributes gea_attributes_getBank;
  static inline gea::NativeIndexAttributes gea_attributes_setBypass;
  static inline gea::NativeIndexAttributes gea_attributes_getBypass;
  static inline gea::NativeIndexAttributes gea_attributes_setPlayhead;
  static inline gea::NativeIndexAttributes gea_attributes_setActiveLength;
  static inline gea::NativeIndexAttributes gea_attributes_getActiveLength;
  static inline gea::NativeIndexAttributes gea_attributes_getStepMode;
  static inline gea::NativeIndexAttributes gea_attributes_getStepTie;
  static inline gea::NativeIndexAttributes gea_attributes_getStepStaccato;
  static inline gea::NativeIndexAttributes gea_attributes_setStepState;
  static inline gea::NativeIndexAttributes gea_attributes_getDirty;
  static inline gea::NativeIndexAttributes gea_attributes_getRevision;
  static inline gea::NativeIndexAttributes gea_attributes_getLastChangedParam;
  static inline gea::NativeIndexAttributes gea_attributes_getLastChangedValue;
  static inline gea::NativeIndexAttributes gea_attributes_getDivision;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_record_type_296& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(baseWidth)>::supported || gea::detail::TraceEdges<decltype(baseHeight)>::supported || gea::detail::TraceEdges<decltype(createSlot)>::supported || gea::detail::TraceEdges<decltype(renderFrame)>::supported || gea::detail::TraceEdges<decltype(getCommandCount)>::supported || gea::detail::TraceEdges<decltype(getCommandOpcode)>::supported || gea::detail::TraceEdges<decltype(getCommandColor)>::supported || gea::detail::TraceEdges<decltype(getCommandParam)>::supported || gea::detail::TraceEdges<decltype(getTextArenaLength)>::supported || gea::detail::TraceEdges<decltype(getTextArenaChar)>::supported || gea::detail::TraceEdges<decltype(pointerDown)>::supported || gea::detail::TraceEdges<decltype(pointerMove)>::supported || gea::detail::TraceEdges<decltype(pointerUp)>::supported || gea::detail::TraceEdges<decltype(wheel)>::supported || gea::detail::TraceEdges<decltype(setBpm)>::supported || gea::detail::TraceEdges<decltype(setDivision)>::supported || gea::detail::TraceEdges<decltype(setKnob)>::supported || gea::detail::TraceEdges<decltype(getKnob)>::supported || gea::detail::TraceEdges<decltype(setBank)>::supported || gea::detail::TraceEdges<decltype(getBank)>::supported || gea::detail::TraceEdges<decltype(setBypass)>::supported || gea::detail::TraceEdges<decltype(getBypass)>::supported || gea::detail::TraceEdges<decltype(setPlayhead)>::supported || gea::detail::TraceEdges<decltype(setActiveLength)>::supported || gea::detail::TraceEdges<decltype(getActiveLength)>::supported || gea::detail::TraceEdges<decltype(getStepMode)>::supported || gea::detail::TraceEdges<decltype(getStepTie)>::supported || gea::detail::TraceEdges<decltype(getStepStaccato)>::supported || gea::detail::TraceEdges<decltype(setStepState)>::supported || gea::detail::TraceEdges<decltype(getDirty)>::supported || gea::detail::TraceEdges<decltype(getRevision)>::supported || gea::detail::TraceEdges<decltype(getLastChangedParam)>::supported || gea::detail::TraceEdges<decltype(getLastChangedValue)>::supported || gea::detail::TraceEdges<decltype(getDivision)>::supported> {
    gea::detail::traceRefs(value.baseWidth, visitor);
    gea::detail::traceRefs(value.baseHeight, visitor);
    gea::detail::traceRefs(value.createSlot, visitor);
    gea::detail::traceRefs(value.renderFrame, visitor);
    gea::detail::traceRefs(value.getCommandCount, visitor);
    gea::detail::traceRefs(value.getCommandOpcode, visitor);
    gea::detail::traceRefs(value.getCommandColor, visitor);
    gea::detail::traceRefs(value.getCommandParam, visitor);
    gea::detail::traceRefs(value.getTextArenaLength, visitor);
    gea::detail::traceRefs(value.getTextArenaChar, visitor);
    gea::detail::traceRefs(value.pointerDown, visitor);
    gea::detail::traceRefs(value.pointerMove, visitor);
    gea::detail::traceRefs(value.pointerUp, visitor);
    gea::detail::traceRefs(value.wheel, visitor);
    gea::detail::traceRefs(value.setBpm, visitor);
    gea::detail::traceRefs(value.setDivision, visitor);
    gea::detail::traceRefs(value.setKnob, visitor);
    gea::detail::traceRefs(value.getKnob, visitor);
    gea::detail::traceRefs(value.setBank, visitor);
    gea::detail::traceRefs(value.getBank, visitor);
    gea::detail::traceRefs(value.setBypass, visitor);
    gea::detail::traceRefs(value.getBypass, visitor);
    gea::detail::traceRefs(value.setPlayhead, visitor);
    gea::detail::traceRefs(value.setActiveLength, visitor);
    gea::detail::traceRefs(value.getActiveLength, visitor);
    gea::detail::traceRefs(value.getStepMode, visitor);
    gea::detail::traceRefs(value.getStepTie, visitor);
    gea::detail::traceRefs(value.getStepStaccato, visitor);
    gea::detail::traceRefs(value.setStepState, visitor);
    gea::detail::traceRefs(value.getDirty, visitor);
    gea::detail::traceRefs(value.getRevision, visitor);
    gea::detail::traceRefs(value.getLastChangedParam, visitor);
    gea::detail::traceRefs(value.getLastChangedValue, visitor);
    gea::detail::traceRefs(value.getDivision, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_record_type_296> gea_stringFieldMetadata[] = {
    {"baseWidth", &gea_record_type_296::gea_present_baseWidth, &gea_record_type_296::gea_attributes_baseWidth},
    {"baseHeight", &gea_record_type_296::gea_present_baseHeight, &gea_record_type_296::gea_attributes_baseHeight},
    {"createSlot", &gea_record_type_296::gea_present_createSlot, &gea_record_type_296::gea_attributes_createSlot},
    {"renderFrame", &gea_record_type_296::gea_present_renderFrame, &gea_record_type_296::gea_attributes_renderFrame},
    {"getCommandCount", &gea_record_type_296::gea_present_getCommandCount, &gea_record_type_296::gea_attributes_getCommandCount},
    {"getCommandOpcode", &gea_record_type_296::gea_present_getCommandOpcode, &gea_record_type_296::gea_attributes_getCommandOpcode},
    {"getCommandColor", &gea_record_type_296::gea_present_getCommandColor, &gea_record_type_296::gea_attributes_getCommandColor},
    {"getCommandParam", &gea_record_type_296::gea_present_getCommandParam, &gea_record_type_296::gea_attributes_getCommandParam},
    {"getTextArenaLength", &gea_record_type_296::gea_present_getTextArenaLength, &gea_record_type_296::gea_attributes_getTextArenaLength},
    {"getTextArenaChar", &gea_record_type_296::gea_present_getTextArenaChar, &gea_record_type_296::gea_attributes_getTextArenaChar},
    {"pointerDown", &gea_record_type_296::gea_present_pointerDown, &gea_record_type_296::gea_attributes_pointerDown},
    {"pointerMove", &gea_record_type_296::gea_present_pointerMove, &gea_record_type_296::gea_attributes_pointerMove},
    {"pointerUp", &gea_record_type_296::gea_present_pointerUp, &gea_record_type_296::gea_attributes_pointerUp},
    {"wheel", &gea_record_type_296::gea_present_wheel, &gea_record_type_296::gea_attributes_wheel},
    {"setBpm", &gea_record_type_296::gea_present_setBpm, &gea_record_type_296::gea_attributes_setBpm},
    {"setDivision", &gea_record_type_296::gea_present_setDivision, &gea_record_type_296::gea_attributes_setDivision},
    {"setKnob", &gea_record_type_296::gea_present_setKnob, &gea_record_type_296::gea_attributes_setKnob},
    {"getKnob", &gea_record_type_296::gea_present_getKnob, &gea_record_type_296::gea_attributes_getKnob},
    {"setBank", &gea_record_type_296::gea_present_setBank, &gea_record_type_296::gea_attributes_setBank},
    {"getBank", &gea_record_type_296::gea_present_getBank, &gea_record_type_296::gea_attributes_getBank},
    {"setBypass", &gea_record_type_296::gea_present_setBypass, &gea_record_type_296::gea_attributes_setBypass},
    {"getBypass", &gea_record_type_296::gea_present_getBypass, &gea_record_type_296::gea_attributes_getBypass},
    {"setPlayhead", &gea_record_type_296::gea_present_setPlayhead, &gea_record_type_296::gea_attributes_setPlayhead},
    {"setActiveLength", &gea_record_type_296::gea_present_setActiveLength, &gea_record_type_296::gea_attributes_setActiveLength},
    {"getActiveLength", &gea_record_type_296::gea_present_getActiveLength, &gea_record_type_296::gea_attributes_getActiveLength},
    {"getStepMode", &gea_record_type_296::gea_present_getStepMode, &gea_record_type_296::gea_attributes_getStepMode},
    {"getStepTie", &gea_record_type_296::gea_present_getStepTie, &gea_record_type_296::gea_attributes_getStepTie},
    {"getStepStaccato", &gea_record_type_296::gea_present_getStepStaccato, &gea_record_type_296::gea_attributes_getStepStaccato},
    {"setStepState", &gea_record_type_296::gea_present_setStepState, &gea_record_type_296::gea_attributes_setStepState},
    {"getDirty", &gea_record_type_296::gea_present_getDirty, &gea_record_type_296::gea_attributes_getDirty},
    {"getRevision", &gea_record_type_296::gea_present_getRevision, &gea_record_type_296::gea_attributes_getRevision},
    {"getLastChangedParam", &gea_record_type_296::gea_present_getLastChangedParam, &gea_record_type_296::gea_attributes_getLastChangedParam},
    {"getLastChangedValue", &gea_record_type_296::gea_present_getLastChangedValue, &gea_record_type_296::gea_attributes_getLastChangedValue},
    {"getDivision", &gea_record_type_296::gea_present_getDivision, &gea_record_type_296::gea_attributes_getDivision},
  };
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("baseWidth", self.gea_present_baseWidth, self.gea_attributes_baseWidth)
      || visit("baseHeight", self.gea_present_baseHeight, self.gea_attributes_baseHeight)
      || visit("createSlot", self.gea_present_createSlot, self.gea_attributes_createSlot)
      || visit("renderFrame", self.gea_present_renderFrame, self.gea_attributes_renderFrame)
      || visit("getCommandCount", self.gea_present_getCommandCount, self.gea_attributes_getCommandCount)
      || visit("getCommandOpcode", self.gea_present_getCommandOpcode, self.gea_attributes_getCommandOpcode)
      || visit("getCommandColor", self.gea_present_getCommandColor, self.gea_attributes_getCommandColor)
      || visit("getCommandParam", self.gea_present_getCommandParam, self.gea_attributes_getCommandParam)
      || visit("getTextArenaLength", self.gea_present_getTextArenaLength, self.gea_attributes_getTextArenaLength)
      || visit("getTextArenaChar", self.gea_present_getTextArenaChar, self.gea_attributes_getTextArenaChar)
      || visit("pointerDown", self.gea_present_pointerDown, self.gea_attributes_pointerDown)
      || visit("pointerMove", self.gea_present_pointerMove, self.gea_attributes_pointerMove)
      || visit("pointerUp", self.gea_present_pointerUp, self.gea_attributes_pointerUp)
      || visit("wheel", self.gea_present_wheel, self.gea_attributes_wheel)
      || visit("setBpm", self.gea_present_setBpm, self.gea_attributes_setBpm)
      || visit("setDivision", self.gea_present_setDivision, self.gea_attributes_setDivision)
      || visit("setKnob", self.gea_present_setKnob, self.gea_attributes_setKnob)
      || visit("getKnob", self.gea_present_getKnob, self.gea_attributes_getKnob)
      || visit("setBank", self.gea_present_setBank, self.gea_attributes_setBank)
      || visit("getBank", self.gea_present_getBank, self.gea_attributes_getBank)
      || visit("setBypass", self.gea_present_setBypass, self.gea_attributes_setBypass)
      || visit("getBypass", self.gea_present_getBypass, self.gea_attributes_getBypass)
      || visit("setPlayhead", self.gea_present_setPlayhead, self.gea_attributes_setPlayhead)
      || visit("setActiveLength", self.gea_present_setActiveLength, self.gea_attributes_setActiveLength)
      || visit("getActiveLength", self.gea_present_getActiveLength, self.gea_attributes_getActiveLength)
      || visit("getStepMode", self.gea_present_getStepMode, self.gea_attributes_getStepMode)
      || visit("getStepTie", self.gea_present_getStepTie, self.gea_attributes_getStepTie)
      || visit("getStepStaccato", self.gea_present_getStepStaccato, self.gea_attributes_getStepStaccato)
      || visit("setStepState", self.gea_present_setStepState, self.gea_attributes_setStepState)
      || visit("getDirty", self.gea_present_getDirty, self.gea_attributes_getDirty)
      || visit("getRevision", self.gea_present_getRevision, self.gea_attributes_getRevision)
      || visit("getLastChangedParam", self.gea_present_getLastChangedParam, self.gea_attributes_getLastChangedParam)
      || visit("getLastChangedValue", self.gea_present_getLastChangedValue, self.gea_attributes_getLastChangedValue)
      || visit("getDivision", self.gea_present_getDivision, self.gea_attributes_getDivision);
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
struct gea_record_type_298 final {
  long long bgCanvas;
  long long bgHeader;
  long long bgPanel;
  long long bgPanelInset;
  long long bgLightCard;
  long long borderSubtle;
  long long borderLight;
  long long accentOrange;
  long long accentOrangeBright;
  long long accentOrangeGlow;
  long long accentAmber;
  long long accentTeal;
  long long accentRed;
  long long textOnDark;
  long long textMutedOnDark;
  long long textOnLight;
  long long textMutedOnLight;
  long long knobBody;
  long long knobInner;
  long long knobTrack;
  long long stepMutedFill;
  long long stepMutedBorder;
  long long stepActiveFill;
  long long stepAccentFill;
  long long stepStaccatoFill;
  long long stepStaccatoGap;
  long long stepTieBridge;
  long long stepOutFill;
  long long stepOutBorder;
  long long stepOutHatch;
  long long playheadLine;
  long long playheadRing;
  long long beatDivider;
  static inline bool gea_present_bgCanvas = true;
  static inline bool gea_present_bgHeader = true;
  static inline bool gea_present_bgPanel = true;
  static inline bool gea_present_bgPanelInset = true;
  static inline bool gea_present_bgLightCard = true;
  static inline bool gea_present_borderSubtle = true;
  static inline bool gea_present_borderLight = true;
  static inline bool gea_present_accentOrange = true;
  static inline bool gea_present_accentOrangeBright = true;
  static inline bool gea_present_accentOrangeGlow = true;
  static inline bool gea_present_accentAmber = true;
  static inline bool gea_present_accentTeal = true;
  static inline bool gea_present_accentRed = true;
  static inline bool gea_present_textOnDark = true;
  static inline bool gea_present_textMutedOnDark = true;
  static inline bool gea_present_textOnLight = true;
  static inline bool gea_present_textMutedOnLight = true;
  static inline bool gea_present_knobBody = true;
  static inline bool gea_present_knobInner = true;
  static inline bool gea_present_knobTrack = true;
  static inline bool gea_present_stepMutedFill = true;
  static inline bool gea_present_stepMutedBorder = true;
  static inline bool gea_present_stepActiveFill = true;
  static inline bool gea_present_stepAccentFill = true;
  static inline bool gea_present_stepStaccatoFill = true;
  static inline bool gea_present_stepStaccatoGap = true;
  static inline bool gea_present_stepTieBridge = true;
  static inline bool gea_present_stepOutFill = true;
  static inline bool gea_present_stepOutBorder = true;
  static inline bool gea_present_stepOutHatch = true;
  static inline bool gea_present_playheadLine = true;
  static inline bool gea_present_playheadRing = true;
  static inline bool gea_present_beatDivider = true;
  static inline gea::NativeIndexAttributes gea_attributes_bgCanvas;
  static inline gea::NativeIndexAttributes gea_attributes_bgHeader;
  static inline gea::NativeIndexAttributes gea_attributes_bgPanel;
  static inline gea::NativeIndexAttributes gea_attributes_bgPanelInset;
  static inline gea::NativeIndexAttributes gea_attributes_bgLightCard;
  static inline gea::NativeIndexAttributes gea_attributes_borderSubtle;
  static inline gea::NativeIndexAttributes gea_attributes_borderLight;
  static inline gea::NativeIndexAttributes gea_attributes_accentOrange;
  static inline gea::NativeIndexAttributes gea_attributes_accentOrangeBright;
  static inline gea::NativeIndexAttributes gea_attributes_accentOrangeGlow;
  static inline gea::NativeIndexAttributes gea_attributes_accentAmber;
  static inline gea::NativeIndexAttributes gea_attributes_accentTeal;
  static inline gea::NativeIndexAttributes gea_attributes_accentRed;
  static inline gea::NativeIndexAttributes gea_attributes_textOnDark;
  static inline gea::NativeIndexAttributes gea_attributes_textMutedOnDark;
  static inline gea::NativeIndexAttributes gea_attributes_textOnLight;
  static inline gea::NativeIndexAttributes gea_attributes_textMutedOnLight;
  static inline gea::NativeIndexAttributes gea_attributes_knobBody;
  static inline gea::NativeIndexAttributes gea_attributes_knobInner;
  static inline gea::NativeIndexAttributes gea_attributes_knobTrack;
  static inline gea::NativeIndexAttributes gea_attributes_stepMutedFill;
  static inline gea::NativeIndexAttributes gea_attributes_stepMutedBorder;
  static inline gea::NativeIndexAttributes gea_attributes_stepActiveFill;
  static inline gea::NativeIndexAttributes gea_attributes_stepAccentFill;
  static inline gea::NativeIndexAttributes gea_attributes_stepStaccatoFill;
  static inline gea::NativeIndexAttributes gea_attributes_stepStaccatoGap;
  static inline gea::NativeIndexAttributes gea_attributes_stepTieBridge;
  static inline gea::NativeIndexAttributes gea_attributes_stepOutFill;
  static inline gea::NativeIndexAttributes gea_attributes_stepOutBorder;
  static inline gea::NativeIndexAttributes gea_attributes_stepOutHatch;
  static inline gea::NativeIndexAttributes gea_attributes_playheadLine;
  static inline gea::NativeIndexAttributes gea_attributes_playheadRing;
  static inline gea::NativeIndexAttributes gea_attributes_beatDivider;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_record_type_298& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(bgCanvas)>::supported || gea::detail::TraceEdges<decltype(bgHeader)>::supported || gea::detail::TraceEdges<decltype(bgPanel)>::supported || gea::detail::TraceEdges<decltype(bgPanelInset)>::supported || gea::detail::TraceEdges<decltype(bgLightCard)>::supported || gea::detail::TraceEdges<decltype(borderSubtle)>::supported || gea::detail::TraceEdges<decltype(borderLight)>::supported || gea::detail::TraceEdges<decltype(accentOrange)>::supported || gea::detail::TraceEdges<decltype(accentOrangeBright)>::supported || gea::detail::TraceEdges<decltype(accentOrangeGlow)>::supported || gea::detail::TraceEdges<decltype(accentAmber)>::supported || gea::detail::TraceEdges<decltype(accentTeal)>::supported || gea::detail::TraceEdges<decltype(accentRed)>::supported || gea::detail::TraceEdges<decltype(textOnDark)>::supported || gea::detail::TraceEdges<decltype(textMutedOnDark)>::supported || gea::detail::TraceEdges<decltype(textOnLight)>::supported || gea::detail::TraceEdges<decltype(textMutedOnLight)>::supported || gea::detail::TraceEdges<decltype(knobBody)>::supported || gea::detail::TraceEdges<decltype(knobInner)>::supported || gea::detail::TraceEdges<decltype(knobTrack)>::supported || gea::detail::TraceEdges<decltype(stepMutedFill)>::supported || gea::detail::TraceEdges<decltype(stepMutedBorder)>::supported || gea::detail::TraceEdges<decltype(stepActiveFill)>::supported || gea::detail::TraceEdges<decltype(stepAccentFill)>::supported || gea::detail::TraceEdges<decltype(stepStaccatoFill)>::supported || gea::detail::TraceEdges<decltype(stepStaccatoGap)>::supported || gea::detail::TraceEdges<decltype(stepTieBridge)>::supported || gea::detail::TraceEdges<decltype(stepOutFill)>::supported || gea::detail::TraceEdges<decltype(stepOutBorder)>::supported || gea::detail::TraceEdges<decltype(stepOutHatch)>::supported || gea::detail::TraceEdges<decltype(playheadLine)>::supported || gea::detail::TraceEdges<decltype(playheadRing)>::supported || gea::detail::TraceEdges<decltype(beatDivider)>::supported> {
    gea::detail::traceRefs(value.bgCanvas, visitor);
    gea::detail::traceRefs(value.bgHeader, visitor);
    gea::detail::traceRefs(value.bgPanel, visitor);
    gea::detail::traceRefs(value.bgPanelInset, visitor);
    gea::detail::traceRefs(value.bgLightCard, visitor);
    gea::detail::traceRefs(value.borderSubtle, visitor);
    gea::detail::traceRefs(value.borderLight, visitor);
    gea::detail::traceRefs(value.accentOrange, visitor);
    gea::detail::traceRefs(value.accentOrangeBright, visitor);
    gea::detail::traceRefs(value.accentOrangeGlow, visitor);
    gea::detail::traceRefs(value.accentAmber, visitor);
    gea::detail::traceRefs(value.accentTeal, visitor);
    gea::detail::traceRefs(value.accentRed, visitor);
    gea::detail::traceRefs(value.textOnDark, visitor);
    gea::detail::traceRefs(value.textMutedOnDark, visitor);
    gea::detail::traceRefs(value.textOnLight, visitor);
    gea::detail::traceRefs(value.textMutedOnLight, visitor);
    gea::detail::traceRefs(value.knobBody, visitor);
    gea::detail::traceRefs(value.knobInner, visitor);
    gea::detail::traceRefs(value.knobTrack, visitor);
    gea::detail::traceRefs(value.stepMutedFill, visitor);
    gea::detail::traceRefs(value.stepMutedBorder, visitor);
    gea::detail::traceRefs(value.stepActiveFill, visitor);
    gea::detail::traceRefs(value.stepAccentFill, visitor);
    gea::detail::traceRefs(value.stepStaccatoFill, visitor);
    gea::detail::traceRefs(value.stepStaccatoGap, visitor);
    gea::detail::traceRefs(value.stepTieBridge, visitor);
    gea::detail::traceRefs(value.stepOutFill, visitor);
    gea::detail::traceRefs(value.stepOutBorder, visitor);
    gea::detail::traceRefs(value.stepOutHatch, visitor);
    gea::detail::traceRefs(value.playheadLine, visitor);
    gea::detail::traceRefs(value.playheadRing, visitor);
    gea::detail::traceRefs(value.beatDivider, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_record_type_298> gea_stringFieldMetadata[] = {
    {"bgCanvas", &gea_record_type_298::gea_present_bgCanvas, &gea_record_type_298::gea_attributes_bgCanvas},
    {"bgHeader", &gea_record_type_298::gea_present_bgHeader, &gea_record_type_298::gea_attributes_bgHeader},
    {"bgPanel", &gea_record_type_298::gea_present_bgPanel, &gea_record_type_298::gea_attributes_bgPanel},
    {"bgPanelInset", &gea_record_type_298::gea_present_bgPanelInset, &gea_record_type_298::gea_attributes_bgPanelInset},
    {"bgLightCard", &gea_record_type_298::gea_present_bgLightCard, &gea_record_type_298::gea_attributes_bgLightCard},
    {"borderSubtle", &gea_record_type_298::gea_present_borderSubtle, &gea_record_type_298::gea_attributes_borderSubtle},
    {"borderLight", &gea_record_type_298::gea_present_borderLight, &gea_record_type_298::gea_attributes_borderLight},
    {"accentOrange", &gea_record_type_298::gea_present_accentOrange, &gea_record_type_298::gea_attributes_accentOrange},
    {"accentOrangeBright", &gea_record_type_298::gea_present_accentOrangeBright, &gea_record_type_298::gea_attributes_accentOrangeBright},
    {"accentOrangeGlow", &gea_record_type_298::gea_present_accentOrangeGlow, &gea_record_type_298::gea_attributes_accentOrangeGlow},
    {"accentAmber", &gea_record_type_298::gea_present_accentAmber, &gea_record_type_298::gea_attributes_accentAmber},
    {"accentTeal", &gea_record_type_298::gea_present_accentTeal, &gea_record_type_298::gea_attributes_accentTeal},
    {"accentRed", &gea_record_type_298::gea_present_accentRed, &gea_record_type_298::gea_attributes_accentRed},
    {"textOnDark", &gea_record_type_298::gea_present_textOnDark, &gea_record_type_298::gea_attributes_textOnDark},
    {"textMutedOnDark", &gea_record_type_298::gea_present_textMutedOnDark, &gea_record_type_298::gea_attributes_textMutedOnDark},
    {"textOnLight", &gea_record_type_298::gea_present_textOnLight, &gea_record_type_298::gea_attributes_textOnLight},
    {"textMutedOnLight", &gea_record_type_298::gea_present_textMutedOnLight, &gea_record_type_298::gea_attributes_textMutedOnLight},
    {"knobBody", &gea_record_type_298::gea_present_knobBody, &gea_record_type_298::gea_attributes_knobBody},
    {"knobInner", &gea_record_type_298::gea_present_knobInner, &gea_record_type_298::gea_attributes_knobInner},
    {"knobTrack", &gea_record_type_298::gea_present_knobTrack, &gea_record_type_298::gea_attributes_knobTrack},
    {"stepMutedFill", &gea_record_type_298::gea_present_stepMutedFill, &gea_record_type_298::gea_attributes_stepMutedFill},
    {"stepMutedBorder", &gea_record_type_298::gea_present_stepMutedBorder, &gea_record_type_298::gea_attributes_stepMutedBorder},
    {"stepActiveFill", &gea_record_type_298::gea_present_stepActiveFill, &gea_record_type_298::gea_attributes_stepActiveFill},
    {"stepAccentFill", &gea_record_type_298::gea_present_stepAccentFill, &gea_record_type_298::gea_attributes_stepAccentFill},
    {"stepStaccatoFill", &gea_record_type_298::gea_present_stepStaccatoFill, &gea_record_type_298::gea_attributes_stepStaccatoFill},
    {"stepStaccatoGap", &gea_record_type_298::gea_present_stepStaccatoGap, &gea_record_type_298::gea_attributes_stepStaccatoGap},
    {"stepTieBridge", &gea_record_type_298::gea_present_stepTieBridge, &gea_record_type_298::gea_attributes_stepTieBridge},
    {"stepOutFill", &gea_record_type_298::gea_present_stepOutFill, &gea_record_type_298::gea_attributes_stepOutFill},
    {"stepOutBorder", &gea_record_type_298::gea_present_stepOutBorder, &gea_record_type_298::gea_attributes_stepOutBorder},
    {"stepOutHatch", &gea_record_type_298::gea_present_stepOutHatch, &gea_record_type_298::gea_attributes_stepOutHatch},
    {"playheadLine", &gea_record_type_298::gea_present_playheadLine, &gea_record_type_298::gea_attributes_playheadLine},
    {"playheadRing", &gea_record_type_298::gea_present_playheadRing, &gea_record_type_298::gea_attributes_playheadRing},
    {"beatDivider", &gea_record_type_298::gea_present_beatDivider, &gea_record_type_298::gea_attributes_beatDivider},
  };
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("bgCanvas", self.gea_present_bgCanvas, self.gea_attributes_bgCanvas)
      || visit("bgHeader", self.gea_present_bgHeader, self.gea_attributes_bgHeader)
      || visit("bgPanel", self.gea_present_bgPanel, self.gea_attributes_bgPanel)
      || visit("bgPanelInset", self.gea_present_bgPanelInset, self.gea_attributes_bgPanelInset)
      || visit("bgLightCard", self.gea_present_bgLightCard, self.gea_attributes_bgLightCard)
      || visit("borderSubtle", self.gea_present_borderSubtle, self.gea_attributes_borderSubtle)
      || visit("borderLight", self.gea_present_borderLight, self.gea_attributes_borderLight)
      || visit("accentOrange", self.gea_present_accentOrange, self.gea_attributes_accentOrange)
      || visit("accentOrangeBright", self.gea_present_accentOrangeBright, self.gea_attributes_accentOrangeBright)
      || visit("accentOrangeGlow", self.gea_present_accentOrangeGlow, self.gea_attributes_accentOrangeGlow)
      || visit("accentAmber", self.gea_present_accentAmber, self.gea_attributes_accentAmber)
      || visit("accentTeal", self.gea_present_accentTeal, self.gea_attributes_accentTeal)
      || visit("accentRed", self.gea_present_accentRed, self.gea_attributes_accentRed)
      || visit("textOnDark", self.gea_present_textOnDark, self.gea_attributes_textOnDark)
      || visit("textMutedOnDark", self.gea_present_textMutedOnDark, self.gea_attributes_textMutedOnDark)
      || visit("textOnLight", self.gea_present_textOnLight, self.gea_attributes_textOnLight)
      || visit("textMutedOnLight", self.gea_present_textMutedOnLight, self.gea_attributes_textMutedOnLight)
      || visit("knobBody", self.gea_present_knobBody, self.gea_attributes_knobBody)
      || visit("knobInner", self.gea_present_knobInner, self.gea_attributes_knobInner)
      || visit("knobTrack", self.gea_present_knobTrack, self.gea_attributes_knobTrack)
      || visit("stepMutedFill", self.gea_present_stepMutedFill, self.gea_attributes_stepMutedFill)
      || visit("stepMutedBorder", self.gea_present_stepMutedBorder, self.gea_attributes_stepMutedBorder)
      || visit("stepActiveFill", self.gea_present_stepActiveFill, self.gea_attributes_stepActiveFill)
      || visit("stepAccentFill", self.gea_present_stepAccentFill, self.gea_attributes_stepAccentFill)
      || visit("stepStaccatoFill", self.gea_present_stepStaccatoFill, self.gea_attributes_stepStaccatoFill)
      || visit("stepStaccatoGap", self.gea_present_stepStaccatoGap, self.gea_attributes_stepStaccatoGap)
      || visit("stepTieBridge", self.gea_present_stepTieBridge, self.gea_attributes_stepTieBridge)
      || visit("stepOutFill", self.gea_present_stepOutFill, self.gea_attributes_stepOutFill)
      || visit("stepOutBorder", self.gea_present_stepOutBorder, self.gea_attributes_stepOutBorder)
      || visit("stepOutHatch", self.gea_present_stepOutHatch, self.gea_attributes_stepOutHatch)
      || visit("playheadLine", self.gea_present_playheadLine, self.gea_attributes_playheadLine)
      || visit("playheadRing", self.gea_present_playheadRing, self.gea_attributes_playheadRing)
      || visit("beatDivider", self.gea_present_beatDivider, self.gea_attributes_beatDivider);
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
double gea_global_decl_f0_145;
double gea_global_decl_f0_150;
double gea_global_decl_f0_158;
gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double)> gea_global_decl_f0_164;
gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double)> gea_global_decl_f0_281;
gea::CallableObject<void(gea::Ref<gea_class_decl_f1_97>, gea::Ref<gea_class_decl_f5_97>)> gea_global_decl_f0_364;
long long gea_global_decl_f1_10;
long long gea_global_decl_f1_16;
long long gea_global_decl_f1_22;
long long gea_global_decl_f1_28;
long long gea_global_decl_f1_34;
long long gea_global_decl_f1_40;
long long gea_global_decl_f1_46;
long long gea_global_decl_f1_52;
long long gea_global_decl_f1_58;
long long gea_global_decl_f1_64;
long long gea_global_decl_f1_70;
long long gea_global_decl_f1_76;
long long gea_global_decl_f1_82;
long long gea_global_decl_f1_88;
long long gea_global_decl_f1_94;
gea::ConstructorObject<gea::Ref<gea_class_decl_f1_97>()> gea_global_decl_f1_97;
gea::CallableObject<double(double, double)> gea_global_decl_f2_101;
gea::CallableObject<double(gea::Ref<gea_class_decl_f1_97>)> gea_global_decl_f2_1021;
gea::CallableObject<double(gea::Ref<gea_class_decl_f1_97>, double, double, double)> gea_global_decl_f2_1055;
gea::CallableObject<double(gea::Ref<gea_class_decl_f1_97>, double, double, double)> gea_global_decl_f2_307;
gea::CallableObject<double(gea::Ref<gea_class_decl_f1_97>, double, double)> gea_global_decl_f2_936;
long long gea_global_decl_f3_10;
long long gea_global_decl_f3_103;
long long gea_global_decl_f3_121;
long long gea_global_decl_f3_127;
long long gea_global_decl_f3_133;
long long gea_global_decl_f3_139;
long long gea_global_decl_f3_145;
long long gea_global_decl_f3_151;
long long gea_global_decl_f3_157;
long long gea_global_decl_f3_16;
long long gea_global_decl_f3_163;
long long gea_global_decl_f3_169;
long long gea_global_decl_f3_175;
long long gea_global_decl_f3_181;
long long gea_global_decl_f3_187;
long long gea_global_decl_f3_193;
long long gea_global_decl_f3_199;
long long gea_global_decl_f3_205;
long long gea_global_decl_f3_211;
long long gea_global_decl_f3_217;
long long gea_global_decl_f3_223;
long long gea_global_decl_f3_229;
long long gea_global_decl_f3_235;
long long gea_global_decl_f3_241;
long long gea_global_decl_f3_247;
long long gea_global_decl_f3_253;
long long gea_global_decl_f3_259;
long long gea_global_decl_f3_265;
gea::CallableObject<double(double)> gea_global_decl_f3_268;
long long gea_global_decl_f3_301;
long long gea_global_decl_f3_307;
long long gea_global_decl_f3_313;
long long gea_global_decl_f3_319;
long long gea_global_decl_f3_325;
long long gea_global_decl_f3_331;
long long gea_global_decl_f3_337;
long long gea_global_decl_f3_343;
long long gea_global_decl_f3_349;
double gea_global_decl_f3_355;
long long gea_global_decl_f3_37;
long long gea_global_decl_f3_375;
gea::CallableObject<double(double)> gea_global_decl_f3_378;
gea::CallableObject<double(double)> gea_global_decl_f3_398;
long long gea_global_decl_f3_4;
long long gea_global_decl_f3_419;
long long gea_global_decl_f3_428;
long long gea_global_decl_f3_437;
gea::CallableObject<bool(double, double, double, double, double, double)> gea_global_decl_f3_443;
long long gea_global_decl_f3_49;
long long gea_global_decl_f3_55;
long long gea_global_decl_f3_61;
long long gea_global_decl_f3_67;
long long gea_global_decl_f3_73;
long long gea_global_decl_f3_79;
long long gea_global_decl_f3_85;
long long gea_global_decl_f3_91;
long long gea_global_decl_f3_97;
gea::ConstructorObject<gea::Ref<gea_class_decl_f4_43>()> gea_global_decl_f4_43;
gea::Ref<gea_record_type_296> gea_global_decl_f4_79;
long long gea_global_decl_f5_10;
long long gea_global_decl_f5_16;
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
gea::CallableObject<double(double, double, double, double)> gea_global_decl_f6_1;
gea::Ref<gea_record_type_298> gea_global_decl_f6_61;
double gea_body_fn_decl_f3_398(long long gea_arg_0);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_155(const gea::Ref<gea_class_decl_f1_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_163(const gea::Ref<gea_class_decl_f1_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_171(const gea::Ref<gea_class_decl_f1_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_179(const gea::Ref<gea_class_decl_f1_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_187(const gea::Ref<gea_class_decl_f1_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_195(const gea::Ref<gea_class_decl_f1_97>& gea_this);
void gea_body_fn_decl_f1_245(const gea::Ref<gea_class_decl_f1_97>& gea_this);
void gea_body_fn_decl_f1_252(const gea::Ref<gea_class_decl_f1_97>& gea_this);
void gea_body_fn_decl_f1_520(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f1_651(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f1_809(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f1_954(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f1_1101(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0, double gea_arg_1);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_110(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_118(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_126(const gea::Ref<gea_class_decl_f5_97>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_137(const gea::Ref<gea_class_decl_f5_97>& gea_this);
void gea_body_fn_decl_f5_341(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4);
void gea_body_fn_decl_f5_376(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5);
void gea_body_fn_decl_f5_414(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5);
void gea_body_fn_decl_f5_452(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, long long gea_arg_6);
void gea_body_fn_decl_f5_493(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, long long gea_arg_5);
void gea_body_fn_decl_f5_531(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3);
void gea_body_fn_decl_f5_563(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, long long gea_arg_6);
void gea_body_fn_decl_f5_604(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3);
void gea_body_fn_decl_f5_636(const gea::Ref<gea_class_decl_f5_97>& gea_this);
void gea_body_fn_decl_f5_656(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, std::string gea_arg_6);
void gea_body_fn_decl_f5_656_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, const std::string& gea_arg_6);
void gea_body_fn_decl_f5_758(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7);
[[maybe_unused]] void gea_body_region_node_f6_SourceFile_0_module_body();
void gea_body_fn_decl_f0_164(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4);
void gea_body_fn_decl_f0_164_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4);
void gea_body_fn_decl_f0_281(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4);
void gea_body_fn_decl_f0_281_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4);
void gea_body_fn_decl_f0_364(gea::Ref<gea_class_decl_f1_97> gea_arg_0, gea::Ref<gea_class_decl_f5_97> gea_arg_1);
void gea_body_fn_decl_f0_364_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0, const gea::Ref<gea_class_decl_f5_97>& gea_arg_1);
long long gea_body_fn_decl_f2_101(double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f2_307(gea::Ref<gea_class_decl_f1_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
long long gea_body_fn_decl_f2_307_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
long long gea_body_fn_decl_f2_936(gea::Ref<gea_class_decl_f1_97> gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f2_936_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f2_1021(gea::Ref<gea_class_decl_f1_97> gea_arg_0);
long long gea_body_fn_decl_f2_1021_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0);
long long gea_body_fn_decl_f2_1055(gea::Ref<gea_class_decl_f1_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
long long gea_body_fn_decl_f2_1055_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
void gea_body_fn_decl_f4_58(const gea::Ref<gea_class_decl_f4_43>& gea_this);
gea::Ref<gea_class_decl_f4_43> gea_body_fn_decl_f4_94();
double gea_body_fn_decl_f4_102(gea::Ref<gea_class_decl_f4_43> gea_arg_0);
double gea_body_fn_decl_f4_102_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_247(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f4_247_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f4_273(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f4_273_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f4_295(gea::Ref<gea_class_decl_f4_43> gea_arg_0);
double gea_body_fn_decl_f4_295_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_309(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f4_309_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
void gea_body_fn_decl_f4_335(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_335_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_362(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_362_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_392(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f4_392_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f4_418(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_418_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_440(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_440_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_486(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_486_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_532(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_532_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_562(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_562_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_584(gea::Ref<gea_class_decl_f4_43> gea_arg_0);
double gea_body_fn_decl_f4_584_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_599(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_599_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_621(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_621_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_643(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_643_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f4_665(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4);
void gea_body_fn_decl_f4_665_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4);
[[maybe_unused]] void gea_body_region_node_f4_SourceFile_0_module_body();
void gea_body_fn_decl_f1_480(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_499(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_610(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0);
long long gea_body_fn_decl_f1_768(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0);
long long gea_body_fn_decl_f1_913(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0);
double gea_body_fn_decl_f1_1055(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f5_145(const gea::Ref<gea_class_decl_f5_97>& gea_this);
void gea_body_fn_decl_f5_164(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, long long gea_arg_9);
double gea_body_fn_decl_f4_134(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_148(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_167(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_186(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f4_214(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_228(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f4_472(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_518(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_742(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_756(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_770(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_784(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
double gea_body_fn_decl_f4_798(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f3_SourceFile_0_module_body();
double gea_body_fn_decl_f3_268(long long gea_arg_0);
double gea_body_fn_decl_f3_378(long long gea_arg_0);
bool gea_body_fn_decl_f3_443(double gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5);
[[maybe_unused]] void gea_body_region_node_f1_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f5_SourceFile_0_module_body();
long long gea_body_fn_decl_f6_1(long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3);
[[maybe_unused]] void gea_body_region_node_f0_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f2_SourceFile_0_module_body();
long long gea_body_fn_decl_f1_203(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_234(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_100(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_105(const gea::Ref<gea_class_decl_f1_97>& gea_this);
double gea_body_fn_decl_f1_110(const gea::Ref<gea_class_decl_f1_97>& gea_this);
double gea_body_fn_decl_f1_115(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_120(const gea::Ref<gea_class_decl_f1_97>& gea_this);
double gea_body_fn_decl_f1_125(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_130(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_135(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_140(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_145(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_150(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_209(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_214(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_219(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_224(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_229(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f1_240(const gea::Ref<gea_class_decl_f1_97>& gea_this);
long long gea_body_fn_decl_f5_100(const gea::Ref<gea_class_decl_f5_97>& gea_this);
long long gea_body_fn_decl_f5_105(const gea::Ref<gea_class_decl_f5_97>& gea_this);
double gea_body_fn_decl_f4_82();
double gea_body_fn_decl_f4_88();
bool gea_class_decl_f4_43::gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
}
bool gea_class_decl_f4_43::gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
}
void gea_class_decl_f4_43::gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
}
void gea_class_decl_f4_43::gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
}
bool gea_class_decl_f4_43::gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
}
bool gea_class_decl_f4_43::gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
}
void gea_class_decl_f4_43::gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    if (gea_present_state) gea_declared.push_back(gea::PropertyKey::string("state"));
    if (gea_present_commands) gea_declared.push_back(gea::PropertyKey::string("commands"));
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
}
bool gea_class_decl_f4_43::gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    if (gea_present_state && gea_attributes_state.enumerable) gea_out.push_back("state");
    if (gea_present_commands && gea_attributes_commands.enumerable) gea_out.push_back("commands");
    return true;
}
inline constexpr char gea_decl_tag_fn_decl_f3_398 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_155 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_163 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_171 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_179 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_187 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_195 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_245 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_252 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_520 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_651 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_809 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_954 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1101 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_110 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_118 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_126 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_137 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_341 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_376 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_414 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_452 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_493 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_531 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_563 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_604 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_636 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_656 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_758 = 0;
inline constexpr char gea_decl_tag_region_node_f6_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_164 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_281 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_364 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_101 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_307 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_936 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1021 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1055 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_58 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_94 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_102 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_247 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_273 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_295 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_309 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_335 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_362 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_392 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_418 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_440 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_486 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_532 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_562 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_584 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_599 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_621 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_643 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_665 = 0;
inline constexpr char gea_decl_tag_region_node_f4_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_480 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_499 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_610 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_768 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_913 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1055 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_145 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_164 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_134 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_148 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_167 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_186 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_214 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_228 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_472 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_518 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_742 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_756 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_770 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_784 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_798 = 0;
inline constexpr char gea_decl_tag_region_node_f3_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_268 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_378 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_443 = 0;
inline constexpr char gea_decl_tag_region_node_f1_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f5_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_1 = 0;
inline constexpr char gea_decl_tag_region_node_f0_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f2_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_203 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_234 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_100 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_105 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_110 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_115 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_120 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_125 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_130 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_135 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_140 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_145 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_150 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_209 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_214 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_219 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_224 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_229 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_240 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_100 = 0;
inline constexpr char gea_decl_tag_fn_decl_f5_105 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_82 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_88 = 0;
[[maybe_unused]] static double gea_body_fn_decl_f3_398_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_398(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_155_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return gea_body_fn_decl_f1_155(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_163_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return gea_body_fn_decl_f1_163(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_171_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return gea_body_fn_decl_f1_171(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_179_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return gea_body_fn_decl_f1_179(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_187_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return gea_body_fn_decl_f1_187(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_195_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return gea_body_fn_decl_f1_195(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_245_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { gea_body_fn_decl_f1_245(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_252_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { gea_body_fn_decl_f1_252(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f1_520_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this, double gea_arg_0) { gea_body_fn_decl_f1_520(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f1_651_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f1_651(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f1_809_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f1_809(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f1_954_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f1_954(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f1_1101_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f1_1101(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_110_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_110(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_118_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_118(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_126_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_126(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_137_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return gea_body_fn_decl_f5_137(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f5_341_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f5_341(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_376_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f5_376(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_414_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f5_414(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_452_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f5_452(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), std::forward<double>(gea_arg_5), static_cast<long long>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_493_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f5_493(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_531_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f5_531(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_563_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f5_563(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), static_cast<long long>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_604_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f5_604(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_636_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { gea_body_fn_decl_f5_636(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f5_656_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, std::string gea_arg_6) { gea_body_fn_decl_f5_656_stable_borrow(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), gea_arg_6); }
[[maybe_unused]] static void gea_body_fn_decl_f5_758_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f5_758(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f0_164_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f0_164_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f0_281_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f0_281_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f0_364_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_arg_0, gea::Ref<gea_class_decl_f5_97> gea_arg_1) { gea_body_fn_decl_f0_364_stable_borrow(gea_arg_0, gea_arg_1); }
[[maybe_unused]] static double gea_body_fn_decl_f2_101_thunk(void*, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f2_101(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_307_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return static_cast<double>(gea_body_fn_decl_f2_307_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_936_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f2_936_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f2_1021_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f2_1021_stable_borrow(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_1055_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return static_cast<double>(gea_body_fn_decl_f2_1055_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3))); }
[[maybe_unused]] static void gea_body_fn_decl_f4_58_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_this) { gea_body_fn_decl_f4_58(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f4_43> gea_body_fn_decl_f4_94_thunk(void*) { return gea_body_fn_decl_f4_94(); }
[[maybe_unused]] static double gea_body_fn_decl_f4_102_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_102_stable_borrow(gea_arg_0); }
[[maybe_unused]] static double gea_body_fn_decl_f4_247_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f4_247_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_273_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f4_273_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_295_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_295_stable_borrow(gea_arg_0); }
[[maybe_unused]] static double gea_body_fn_decl_f4_309_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f4_309_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_335_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f4_335_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_362_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f4_362_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_392_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f4_392_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_418_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f4_418_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_440_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f4_440_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_486_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f4_486_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_532_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f4_532_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_562_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f4_562_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_584_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_584_stable_borrow(gea_arg_0); }
[[maybe_unused]] static double gea_body_fn_decl_f4_599_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f4_599_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_621_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f4_621_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_643_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f4_643_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_665_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f4_665_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f1_480_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { gea_body_fn_decl_f1_480(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_499_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_499(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_610_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f1_610(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f1_768_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f1_768(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f1_913_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f1_913(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f1_1055_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this, double gea_arg_0) { return gea_body_fn_decl_f1_1055(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f5_145_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { gea_body_fn_decl_f5_145(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f5_164_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9) { gea_body_fn_decl_f5_164(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), static_cast<long long>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_134_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_134(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_148_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f4_148(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_167_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f4_167(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_186_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f4_186(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_214_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_214(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_228_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f4_228(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_472_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_472(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_518_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_518(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_742_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_742(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_756_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_756(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_770_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_770(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_784_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_784(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_798_thunk(void*, gea::Ref<gea_class_decl_f4_43> gea_arg_0) { return gea_body_fn_decl_f4_798(std::forward<gea::Ref<gea_class_decl_f4_43>>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_268_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_268(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_378_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_378(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static bool gea_body_fn_decl_f3_443_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { return gea_body_fn_decl_f3_443(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static double gea_body_fn_decl_f6_1_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return static_cast<double>(gea_body_fn_decl_f6_1(static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3))); }
[[maybe_unused]] static double gea_body_fn_decl_f1_203_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_203(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_234_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_234(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_100_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_100(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_105_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_105(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_110_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return gea_body_fn_decl_f1_110(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_115_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return gea_body_fn_decl_f1_115(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_120_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_120(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_125_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return gea_body_fn_decl_f1_125(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f1_130_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_130(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_135_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_135(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_140_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_140(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_145_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_145(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_150_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_150(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_209_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_209(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_214_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_214(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_219_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_219(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_224_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_224(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_229_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_229(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_240_thunk(void*, gea::Ref<gea_class_decl_f1_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f1_240(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f5_100_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f5_100(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f5_105_thunk(void*, gea::Ref<gea_class_decl_f5_97> gea_this) { return static_cast<double>(gea_body_fn_decl_f5_105(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_82_thunk(void*) { return gea_body_fn_decl_f4_82(); }
[[maybe_unused]] static double gea_body_fn_decl_f4_88_thunk(void*) { return gea_body_fn_decl_f4_88(); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f1_97> gea_construct_decl_f1_97(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f1_97::gea_method_state.get() != gea_method_state) gea_class_decl_f1_97::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f1_97> gea_this = gea::makeRef<gea_class_decl_f1_97>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_100(gea_this); gea_this->bpm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_105(gea_this); gea_this->divisionIndex = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_110(gea_this); gea_this->depth = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_115(gea_this); gea_this->gate = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_120(gea_this); gea_this->mix = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_125(gea_this); gea_this->swing = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_140(gea_this); gea_this->playheadStep = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_145(gea_this); gea_this->activeLengthA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_150(gea_this); gea_this->activeLengthB = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_155(gea_this); gea_this->stepModeA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_163(gea_this); gea_this->stepTieA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_171(gea_this); gea_this->stepStaccatoA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_179(gea_this); gea_this->stepModeB = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_187(gea_this); gea_this->stepTieB = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_195(gea_this); gea_this->stepStaccatoB = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_203(gea_this); gea_this->activeDragKnob = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_219(gea_this); gea_this->hoverTarget = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_224(gea_this); gea_this->dirty = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_229(gea_this); gea_this->revision = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f1_234(gea_this); gea_this->lastChangedParam = gea_field_initializer_value; }
gea_body_fn_decl_f1_245(gea_this);
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f1_97> gea_construct_decl_f1_97_thunk(void* gea_environment) { return gea_construct_decl_f1_97(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f4_43> gea_construct_decl_f4_43(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f4_43::gea_method_state.get() != gea_method_state) gea_class_decl_f4_43::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f4_43> gea_this = gea::makeRef<gea_class_decl_f4_43>();
gea_body_fn_decl_f4_58(gea_this);
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f4_43> gea_construct_decl_f4_43_thunk(void* gea_environment) { return gea_construct_decl_f4_43(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f5_97> gea_construct_decl_f5_97(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f5_97::gea_method_state.get() != gea_method_state) gea_class_decl_f5_97::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f5_97> gea_this = gea::makeRef<gea_class_decl_f5_97>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_110(gea_this); gea_this->opcodes = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_118(gea_this); gea_this->colors = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_126(gea_this); gea_this->params = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f5_137(gea_this); gea_this->textArena = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f5_97> gea_construct_decl_f5_97_thunk(void* gea_environment) { return gea_construct_decl_f5_97(static_cast<gea::NativeClassMethodState*>(gea_environment)); }

double gea_body_fn_decl_f3_398(long long gea_arg_0) {
long long b0;
double v1;
b0 = gea_arg_0;
v1 = gea_body_fn_decl_f3_378((b0));
return ((v1 + (44.5)) - (4));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_155(const gea::Ref<gea_class_decl_f1_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((16)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_163(const gea::Ref<gea_class_decl_f1_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((16)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_171(const gea::Ref<gea_class_decl_f1_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((16)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_179(const gea::Ref<gea_class_decl_f1_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((16)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_187(const gea::Ref<gea_class_decl_f1_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((16)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f1_195(const gea::Ref<gea_class_decl_f1_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((16)))));
}
void gea_body_fn_decl_f1_245(const gea::Ref<gea_class_decl_f1_97>& gea_this) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_252(gea_this);
return;
}
void gea_body_fn_decl_f1_252(const gea::Ref<gea_class_decl_f1_97>& gea_this) {
gea::Ref<gea::ArrayObject<double>> v0;
gea::Ref<gea::ArrayObject<double>> b1;
gea::Ref<gea::ArrayObject<double>> v1;
gea::Ref<gea::ArrayObject<double>> b2;
gea::Ref<gea::ArrayObject<double>> v2;
gea::Ref<gea::ArrayObject<double>> b3;
gea::Ref<gea::ArrayObject<double>> v3;
gea::Ref<gea::ArrayObject<double>> b4;
gea::Ref<gea::ArrayObject<double>> v4;
gea::Ref<gea::ArrayObject<double>> b5;
gea::Ref<gea::ArrayObject<double>> v5;
gea::Ref<gea::ArrayObject<double>> b6;
long long b0;
gea::ArrayObject<double>::Cell* gea_dense_0;
gea::ArrayObject<double>::Cell* gea_dense_1;
gea::ArrayObject<double>::Cell* gea_dense_2;
gea::ArrayObject<double>::Cell* gea_dense_3;
gea::ArrayObject<double>::Cell* gea_dense_4;
gea::ArrayObject<double>::Cell* gea_dense_5;
bool gea_dense_ok_0;
v0 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v0[] = {
  (2), (1), (0), (1), (1), (1), (2), (1), (1), (0), (2), (1), (1), (0), (1), (0),
};
gea::runtime::array::appendTable(v0, gea_table_v0, 16);
b1 = std::move(v0);
v1 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v1[] = {
  (1), (0), (0), (0), (0), (0), (1), (1), (0), (0), (0), (0), (0), (0), (0), (0),
};
gea::runtime::array::appendTable(v1, gea_table_v1, 16);
b2 = std::move(v1);
v2 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v2[] = {
  (0), (0), (0), (1), (0), (1), (0), (0), (0), (0), (0), (1), (0), (0), (0), (0),
};
gea::runtime::array::appendTable(v2, gea_table_v2, 16);
b3 = std::move(v2);
v3 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v3[] = {
  (2), (0), (1), (1), (2), (0), (1), (0), (2), (1), (0), (1), (1), (1), (0), (2),
};
gea::runtime::array::appendTable(v3, gea_table_v3, 16);
b4 = std::move(v3);
v4 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v4[] = {
  (0), (0), (1), (0), (0), (0), (0), (0), (1), (0), (0), (0), (1), (0), (0), (0),
};
gea::runtime::array::appendTable(v4, gea_table_v4, 16);
b5 = std::move(v4);
v5 = gea::makeRef<gea::ArrayObject<double>>();
static const double gea_table_v5[] = {
  (1), (0), (0), (0), (1), (0), (1), (0), (0), (0), (0), (1), (0), (0), (0), (1),
};
gea::runtime::array::appendTable(v5, gea_table_v5, 16);
b6 = std::move(v5);
b0 = (0);
gea_dense_0 = b1->cells.data();
gea_dense_1 = b2->cells.data();
gea_dense_2 = b3->cells.data();
gea_dense_3 = b4->cells.data();
gea_dense_4 = b5->cells.data();
gea_dense_5 = b6->cells.data();
gea_dense_ok_0 = b1->hasOrdinaryDenseStorage() && b1->holes.empty() && gea::denseIndexWindow(b1->cells.size(), b0, 0, (16), 1, false, false) && b2->hasOrdinaryDenseStorage() && b2->holes.empty() && gea::denseIndexWindow(b2->cells.size(), b0, 0, (16), 1, false, false) && b3->hasOrdinaryDenseStorage() && b3->holes.empty() && gea::denseIndexWindow(b3->cells.size(), b0, 0, (16), 1, false, false) && b4->hasOrdinaryDenseStorage() && b4->holes.empty() && gea::denseIndexWindow(b4->cells.size(), b0, 0, (16), 1, false, false) && b5->hasOrdinaryDenseStorage() && b5->holes.empty() && gea::denseIndexWindow(b5->cells.size(), b0, 0, (16), 1, false, false) && b6->hasOrdinaryDenseStorage() && b6->holes.empty() && gea::denseIndexWindow(b6->cells.size(), b0, 0, (16), 1, false, false);
block1:
if (!(((b0)) < 16LL)) goto block5;
gea_this->stepModeA->setElementAtIndex((b0), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_0[static_cast<std::size_t>((b0))].value : b1->readElementAtIndex((b0)))));
gea_this->stepTieA->setElementAtIndex((b0), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_1[static_cast<std::size_t>((b0))].value : b2->readElementAtIndex((b0)))));
gea_this->stepStaccatoA->setElementAtIndex((b0), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_2[static_cast<std::size_t>((b0))].value : b3->readElementAtIndex((b0)))));
gea_this->stepModeB->setElementAtIndex((b0), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_3[static_cast<std::size_t>((b0))].value : b4->readElementAtIndex((b0)))));
gea_this->stepTieB->setElementAtIndex((b0), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_4[static_cast<std::size_t>((b0))].value : b5->readElementAtIndex((b0)))));
gea_this->stepStaccatoB->setElementAtIndex((b0), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_5[static_cast<std::size_t>((b0))].value : b6->readElementAtIndex((b0)))));
b0 = ((b0) + 1);
goto block1;
block5:
gea_this->activeLengthA = (12);
gea_this->activeLengthB = (16);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_this);
return;
}
void gea_body_fn_decl_f1_520(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0) {
long long v0;
long long b0;
b0 = gea_arg_0;
if (!(((b0)) < 1LL)) goto block2;
v0 = (1);
goto block3;
block2:
{
long long v1;
if (!(((b0)) > 16LL)) goto block5;
v1 = (16);
goto block6;
block5:
v1 = (gea::integerBitwiseOr((b0), (0)));
block6:
v0 = v1;
}
block3:
{
long long b1;
b1 = v0;
if (!(((gea_this->selectedBank)) == 0LL)) goto block8;
gea_this->activeLengthA = (b1);
goto block9;
block8:
gea_this->activeLengthB = (b1);
block9:
if (!((gea_this->playheadStep) >= (b1))) goto block12;
gea_this->playheadStep = (0);
block12:
gea_this->lastChangedParam = (20);
gea_this->lastChangedValue = (b1);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_this);
return;
}
}
void gea_body_fn_decl_f1_651(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0, long long gea_arg_1) {
long long b0;
long long b1;
b0 = gea_arg_0;
b1 = gea_arg_1;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 16LL);
if (v0) goto block4;
if (!(((gea_this->selectedBank)) == 0LL)) goto block8;
gea_this->stepModeA->setElementIntegerAtIndex((b0), (b1));
if (!(((b1)) == 0LL)) goto block12;
gea_this->stepTieA->setElementIntegerAtIndex((b0), (0));
gea_this->stepStaccatoA->setElementIntegerAtIndex((b0), (0));
goto block12;
block8:
gea_this->stepModeB->setElementIntegerAtIndex((b0), (b1));
if (!(((b1)) == 0LL)) goto block12;
gea_this->stepTieB->setElementIntegerAtIndex((b0), (0));
gea_this->stepStaccatoB->setElementIntegerAtIndex((b0), (0));
block12:
gea_this->lastChangedParam = (20);
gea_this->lastChangedValue = (b0);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_this);
return;
}
block4:
return;
}
void gea_body_fn_decl_f1_809(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0, long long gea_arg_1) {
long long b0;
long long b1;
b0 = gea_arg_0;
b1 = gea_arg_1;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = ((b0) >= (static_cast<long long>((16)) - (1)));
if (v0) goto block4;
if (!(((gea_this->selectedBank)) == 0LL)) goto block8;
{
long long v1;
long long v10;
v10 = b0;
if (!((((b1)) != 0))) goto block10;
v1 = (1);
goto block11;
block10:
v1 = (0);
block11:
gea_this->stepTieA->setElementIntegerAtIndex(v10, v1);
if (!((((b1)) != 0))) goto block15;
gea_this->stepStaccatoA->setElementIntegerAtIndex((b0), (0));
goto block15;
}
block8:
{
long long v2;
long long v16;
v16 = b0;
if (!((((b1)) != 0))) goto block17;
v2 = (1);
goto block18;
block17:
v2 = (0);
block18:
gea_this->stepTieB->setElementIntegerAtIndex(v16, v2);
if (!((((b1)) != 0))) goto block15;
gea_this->stepStaccatoB->setElementIntegerAtIndex((b0), (0));
}
block15:
gea_this->lastChangedParam = (20);
gea_this->lastChangedValue = (b0);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_this);
return;
}
block4:
return;
}
void gea_body_fn_decl_f1_954(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0, long long gea_arg_1) {
long long b0;
long long b1;
b0 = gea_arg_0;
b1 = gea_arg_1;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 16LL);
if (v0) goto block4;
if (!(((gea_this->selectedBank)) == 0LL)) goto block8;
{
long long v1;
long long v9;
v9 = b0;
if (!((((b1)) != 0))) goto block10;
v1 = (1);
goto block11;
block10:
v1 = (0);
block11:
gea_this->stepStaccatoA->setElementIntegerAtIndex(v9, v1);
if (!((((b1)) != 0))) goto block15;
gea_this->stepTieA->setElementIntegerAtIndex((b0), (0));
goto block15;
}
block8:
{
long long v2;
long long v15;
v15 = b0;
if (!((((b1)) != 0))) goto block17;
v2 = (1);
goto block18;
block17:
v2 = (0);
block18:
gea_this->stepStaccatoB->setElementIntegerAtIndex(v15, v2);
if (!((((b1)) != 0))) goto block15;
gea_this->stepTieB->setElementIntegerAtIndex((b0), (0));
}
block15:
gea_this->lastChangedParam = (20);
gea_this->lastChangedValue = (b0);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_this);
return;
}
block4:
return;
}
void gea_body_fn_decl_f1_1101(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0, double gea_arg_1) {
double v0;
long long b0;
b0 = gea_arg_0;
if (!((gea_arg_1) < (0))) goto block2;
v0 = (0);
goto block3;
block2:
{
double v1;
if (!((gea_arg_1) > (1))) goto block5;
v1 = (1);
goto block6;
block5:
v1 = (gea_arg_1);
block6:
v0 = v1;
}
block3:
{
double b1;
b1 = v0;
if (!(((b0)) == 0LL)) goto block8;
gea_this->depth = (b1);
goto block9;
block8:
if (!(((b0)) == 1LL)) goto block11;
gea_this->gate = (b1);
goto block9;
block11:
if (!(((b0)) == 2LL)) goto block14;
gea_this->mix = (b1);
goto block9;
block14:
if (!(((b0)) == 3LL)) goto block17;
gea_this->swing = (b1);
goto block9;
block17:
return;
block9:
gea_this->lastChangedParam = (b0);
gea_this->lastChangedValue = (b1);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_this);
return;
}
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_110(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_118(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((1024)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f5_126(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((1024)) * (8))))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f5_137(const gea::Ref<gea_class_decl_f5_97>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((4096)))));
}
void gea_body_fn_decl_f5_341(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_1;
b1 = gea_arg_3;
b2 = gea_arg_4;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (1), (b2), (gea_arg_0), (b0), (gea_arg_2), (b1), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_376(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_2;
b1 = gea_arg_3;
b2 = gea_arg_4;
b3 = gea_arg_5;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (2), (b3), (gea_arg_0), (gea_arg_1), (b0), (b1), (b2), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_414(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_1;
b1 = gea_arg_3;
b2 = gea_arg_4;
b3 = gea_arg_5;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (3), (b3), (gea_arg_0), (b0), (gea_arg_2), (b1), (b2), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_452(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, long long gea_arg_6) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_1;
b1 = gea_arg_3;
b2 = gea_arg_4;
b3 = gea_arg_6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (4), (b3), (gea_arg_0), (b0), (gea_arg_2), (b1), (b2), (gea_arg_5), (0), (0));
return;
}
void gea_body_fn_decl_f5_493(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, long long gea_arg_5) {
long long b0;
b0 = gea_arg_5;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (5), (b0), (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_531(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3) {
long long b0;
b0 = gea_arg_3;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (6), (b0), (gea_arg_0), (gea_arg_1), (gea_arg_2), (0), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_563(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, long long gea_arg_6) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (7), (b2), (gea_arg_0), (b0), (b1), (gea_arg_3), (gea_arg_4), (gea_arg_5), (0), (0));
return;
}
void gea_body_fn_decl_f5_604(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
b3 = gea_arg_3;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (9), (0), (b0), (b1), (b2), (b3), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_636(const gea::Ref<gea_class_decl_f5_97>& gea_this) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (10), (0), (0), (0), (0), (0), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f5_656_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, const std::string& gea_arg_6) {
long long b1;
long long b2;
long long b3;
long long b4;
long long b5;
double b6;
long long b7;
b1 = gea_arg_1;
b2 = gea_arg_2;
b3 = gea_arg_3;
b4 = gea_arg_4;
b5 = gea_arg_5;
b6 = (gea_this->textLen);
b7 = (static_cast<double>(gea::runtime::string::utf16Length(gea_arg_6)));
if (!(((b6) + (b7)) > (4096))) goto block3;
return;
block3:
{
long long b0;
long long v6;
double v7;
gea::runtime::string::Utf16Metadata gea_string_metadata_0;
std::size_t gea_string_metadata_0_units;
bool gea_string_metadata_0_basic_latin;
b0 = (0);
v6 = b7;
v7 = b6;
gea_string_metadata_0 = gea::runtime::string::utf16Metadata(gea_arg_6);
gea_string_metadata_0_units = gea_string_metadata_0.units;
gea_string_metadata_0_basic_latin = gea_string_metadata_0.basicLatin;
block4:
if (!((b0) < v6)) goto block8;
{
double v11;
gea::runtime::string::CodeUnit v13;
v11 = v7 + (b0);
v13 = gea::runtime::string::charCodeAtWithMetadata(gea_arg_6, (b0), gea_string_metadata_0_units, gea_string_metadata_0_basic_latin, gea_string_metadata_0.cursor);
gea_this->textArena->setElement(v11, v13);
b0 = ((b0) + 1);
goto block4;
}
block8:
gea_this->textLen = ((b6) + (b7));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (8), (b5), (gea_arg_0), (b1), (b2), (b3), (b4), (b6), (b7), (0));
return;
}
}
void gea_body_fn_decl_f5_656(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, std::string gea_arg_6) {
return gea_body_fn_decl_f5_656_stable_borrow(gea_this, std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), gea_arg_6);
}
void gea_body_fn_decl_f5_758(const gea::Ref<gea_class_decl_f5_97>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7) {
long long b0;
long long b1;
long long b2;
long long b3;
long long b4;
long long b5;
double b6;
double b7;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_3;
b3 = gea_arg_4;
b4 = gea_arg_5;
b5 = gea_arg_7;
b6 = (gea_this->textLen);
b7 = (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_6))));
if (!((b7) < (0))) goto block3;
if (!((gea_this->textLen) < (4096))) goto block6;
gea_this->textArena->setElement((gea_this->textLen), (45));
gea_this->textLen = ((gea_this->textLen) + (1));
block6:
b7 = (-(b7));
block3:
{
double b8;
b8 = (gea_this->textLen);
if (!((b7) == (0))) goto block8;
if (!((gea_this->textLen) < (4096))) goto block12;
gea_this->textArena->setElement((gea_this->textLen), (48));
gea_this->textLen = ((gea_this->textLen) + (1));
goto block12;
block8: ;

block13:
if (!((b7) > (0))) goto block19;
{
bool v0;
v0 = ((gea_this->textLen) < (4096));
if (!(v0)) goto block19;
{
double b9;
b9 = (gea::remainder((b7), (10)));
gea_this->textArena->setElement((gea_this->textLen), ((48) + (b9)));
gea_this->textLen = ((gea_this->textLen) + (1));
b7 = (((b7) - (b9)) / (10));
goto block13;
}
}
block19:
{
double b10;
double b11;
b10 = (b8);
b11 = ((gea_this->textLen) - (1));
block20:
if (!((b10) < (b11))) goto block12;
{
long long b12;
b12 = (gea_this->textArena->elementAt((b10)));
gea_this->textArena->setElementIntegerAtIndex((b10), (gea_this->textArena->elementAt((b11))));
gea_this->textArena->setElementIntegerAtIndex((b11), (b12));
b10 = ((b10) + (1));
b11 = ((b11) - (1));
goto block20;
}
}
block12:
if (!(((b5)) > 0LL)) goto block29;
{
bool v1;
v1 = ((gea_this->textLen) < (4096));
if (!(v1)) goto block29;
gea_this->textArena->setElement((gea_this->textLen), (b5));
gea_this->textLen = ((gea_this->textLen) + (1));
}
block29:
{
double b13;
b13 = ((gea_this->textLen) - (b6));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_164(gea_this, (8), (b4), (gea_arg_0), (b0), (b1), (b2), (b3), (b6), (b13), (0));
return;
}
}
}
[[maybe_unused]] void gea_body_region_node_f6_SourceFile_0_module_body() {
long long v1;
long long v2;
long long v3;
long long v4;
long long v5;
long long v6;
long long v7;
long long v8;
long long v9;
long long v10;
long long v11;
long long v12;
long long v13;
long long v14;
long long v15;
long long v16;
long long v17;
long long v18;
long long v19;
long long v20;
long long v21;
long long v22;
long long v23;
long long v24;
long long v25;
long long v26;
long long v27;
long long v28;
long long v29;
long long v30;
long long v31;
long long v32;
long long v33;
gea::Ref<gea_record_type_298> v34;
gea_global_decl_f6_1 = (gea::CallableObject<double(double, double, double, double)>{&gea_body_fn_decl_f6_1_thunk, nullptr});
v1 = gea_body_fn_decl_f6_1((243), (241), (236), (255));
v2 = gea_body_fn_decl_f6_1((31), (34), (38), (255));
v3 = gea_body_fn_decl_f6_1((39), (43), (48), (255));
v4 = gea_body_fn_decl_f6_1((26), (29), (33), (255));
v5 = gea_body_fn_decl_f6_1((233), (230), (222), (255));
v6 = gea_body_fn_decl_f6_1((56), (61), (68), (255));
v7 = gea_body_fn_decl_f6_1((209), (204), (194), (255));
v8 = gea_body_fn_decl_f6_1((249), (115), (22), (255));
v9 = gea_body_fn_decl_f6_1((255), (148), (66), (255));
v10 = gea_body_fn_decl_f6_1((249), (115), (22), (58));
v11 = gea_body_fn_decl_f6_1((245), (158), (11), (255));
v12 = gea_body_fn_decl_f6_1((20), (184), (166), (255));
v13 = gea_body_fn_decl_f6_1((220), (38), (38), (255));
v14 = gea_body_fn_decl_f6_1((243), (244), (246), (255));
v15 = gea_body_fn_decl_f6_1((156), (163), (175), (255));
v16 = gea_body_fn_decl_f6_1((28), (31), (35), (255));
v17 = gea_body_fn_decl_f6_1((102), (107), (115), (255));
v18 = gea_body_fn_decl_f6_1((48), (52), (59), (255));
v19 = gea_body_fn_decl_f6_1((34), (37), (42), (255));
v20 = gea_body_fn_decl_f6_1((72), (77), (86), (255));
v21 = gea_body_fn_decl_f6_1((36), (40), (46), (255));
v22 = gea_body_fn_decl_f6_1((55), (60), (68), (255));
v23 = gea_body_fn_decl_f6_1((249), (115), (22), (255));
v24 = gea_body_fn_decl_f6_1((255), (166), (77), (255));
v25 = gea_body_fn_decl_f6_1((245), (158), (11), (255));
v26 = gea_body_fn_decl_f6_1((20), (22), (26), (255));
v27 = gea_body_fn_decl_f6_1((251), (134), (48), (255));
v28 = gea_body_fn_decl_f6_1((29), (32), (37), (255));
v29 = gea_body_fn_decl_f6_1((42), (46), (52), (255));
v30 = gea_body_fn_decl_f6_1((54), (58), (65), (255));
v31 = gea_body_fn_decl_f6_1((255), (255), (255), (230));
v32 = gea_body_fn_decl_f6_1((255), (255), (255), (255));
v33 = gea_body_fn_decl_f6_1((82), (88), (98), (255));
v34 = gea::makeRef<gea_record_type_298>();
v34->bgCanvas = v1;
v34->bgHeader = v2;
v34->bgPanel = v3;
v34->bgPanelInset = v4;
v34->bgLightCard = v5;
v34->borderSubtle = v6;
v34->borderLight = v7;
v34->accentOrange = v8;
v34->accentOrangeBright = v9;
v34->accentOrangeGlow = v10;
v34->accentAmber = v11;
v34->accentTeal = v12;
v34->accentRed = v13;
v34->textOnDark = v14;
v34->textMutedOnDark = v15;
v34->textOnLight = v16;
v34->textMutedOnLight = v17;
v34->knobBody = v18;
v34->knobInner = v19;
v34->knobTrack = v20;
v34->stepMutedFill = v21;
v34->stepMutedBorder = v22;
v34->stepActiveFill = v23;
v34->stepAccentFill = v24;
v34->stepStaccatoFill = v25;
v34->stepStaccatoGap = v26;
v34->stepTieBridge = v27;
v34->stepOutFill = v28;
v34->stepOutBorder = v29;
v34->stepOutHatch = v30;
v34->playheadLine = v31;
v34->playheadRing = v32;
v34->beatDivider = v33;
gea_global_decl_f6_61 = std::move(v34);
return;
}
void gea_body_fn_decl_f0_164_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_1;
b1 = gea_arg_3;
b2 = gea_arg_4;
if (!(((b0)) == 0LL)) goto block2;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (16), (1), (1), (b2), ("1/4"));
goto block3;
block2:
if (!(((b0)) == 1LL)) goto block5;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (16), (1), (1), (b2), ("1/8"));
goto block3;
block5:
if (!(((b0)) == 2LL)) goto block8;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (16), (1), (1), (b2), ("1/8T"));
goto block3;
block8:
if (!(((b0)) == 3LL)) goto block11;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (16), (1), (1), (b2), ("1/16"));
goto block3;
block11:
if (!(((b0)) == 4LL)) goto block14;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (16), (1), (1), (b2), ("1/16T"));
goto block3;
block14:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (16), (1), (1), (b2), ("1/32"));
block3:
return;
}
void gea_body_fn_decl_f0_164(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
return gea_body_fn_decl_f0_164_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4));
}
void gea_body_fn_decl_f0_281_stable_borrow(const gea::Ref<gea_class_decl_f5_97>& gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_1;
b1 = gea_arg_3;
b2 = gea_arg_4;
if (!(((b0)) == 0LL)) goto block2;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (11), (1), (1), (b2), ("DEPTH"));
goto block3;
block2:
if (!(((b0)) == 1LL)) goto block5;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (11), (1), (1), (b2), ("GATE"));
goto block3;
block5:
if (!(((b0)) == 2LL)) goto block8;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (11), (1), (1), (b2), ("MIX"));
goto block3;
block8:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_0, (gea_arg_2), (b1), (11), (1), (1), (b2), ("SWING"));
block3:
return;
}
void gea_body_fn_decl_f0_281(gea::Ref<gea_class_decl_f5_97> gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
return gea_body_fn_decl_f0_281_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4));
}
void gea_body_fn_decl_f0_364_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0, const gea::Ref<gea_class_decl_f5_97>& gea_arg_1) {
long long v0;
long long v58;
bool b39;
bool b40;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_145(gea_arg_1);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_341(gea_arg_1, (0), (0), (900), (420), (gea_global_decl_f6_61->bgCanvas));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_376(gea_arg_1, (0.5), (0.5), (static_cast<long long>((900)) - (1)), (static_cast<long long>((420)) - (1)), (1), (gea_global_decl_f6_61->borderLight));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_341(gea_arg_1, (0), (0), (900), (58), (gea_global_decl_f6_61->bgHeader));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_341(gea_arg_1, (0), (static_cast<long long>((58)) - (2)), (900), (2), (gea_global_decl_f6_61->accentOrange));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_531(gea_arg_1, (28), (29), (5), (gea_global_decl_f6_61->accentOrange));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (40), (24), (22), (10), (5), (gea_global_decl_f6_61->accentOrange));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_531(gea_arg_1, (72), (29), (5), (gea_global_decl_f6_61->accentOrangeBright));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (90), (17), (20), (0), (1), (gea_global_decl_f6_61->textOnDark), ("MORSE"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (180), (22), (11), (0), (0), (gea_global_decl_f6_61->textMutedOnDark), ("RHYTHMIC TREMOLO  //  GEASTACK UI POC"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (static_cast<long long>((560)) - (4)), (static_cast<long long>((14)) - (3)), ((static_cast<long long>((68)) * (2)) + (14)), (static_cast<long long>((30)) + (6)), (7), (gea_global_decl_f6_61->bgPanelInset));
v58 = gea_arg_0->selectedBank;
b39 = ((v58) == 0LL);
b40 = ((v58) == 1LL);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b39)) goto block2;
v0 = (gea_global_decl_f6_61->accentOrange);
goto block3;
block2:
{
long long v1;
if (!(((gea_arg_0->hoverTarget)) == 300LL)) goto block5;
v1 = (gea_global_decl_f6_61->knobBody);
goto block6;
block5:
v1 = (gea_global_decl_f6_61->bgPanel);
block6:
v0 = v1;
}
block3:
{
long long v2;
double v68;
long long v69;
gea_body_fn_decl_f5_414(gea_arg_1, (560), (14), (68), (30), (5), v0);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v68 = (560) + (gea::float64Product((68) * (0.5)));
v69 = static_cast<long long>((14)) + (9);
if (!(b39)) goto block8;
v2 = (gea_global_decl_f6_61->bgHeader);
goto block9;
block8:
v2 = (gea_global_decl_f6_61->textOnDark);
block9:
{
long long v3;
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, v68, v69, (12), (1), (1), v2, ("BANK A"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b40)) goto block11;
v3 = (gea_global_decl_f6_61->accentTeal);
goto block12;
block11:
{
long long v4;
if (!(((gea_arg_0->hoverTarget)) == 301LL)) goto block14;
v4 = (gea_global_decl_f6_61->knobBody);
goto block15;
block14:
v4 = (gea_global_decl_f6_61->bgPanel);
block15:
v3 = v4;
}
block12:
{
long long v5;
double v80;
long long v81;
gea_body_fn_decl_f5_414(gea_arg_1, (634), (14), (68), (30), (5), v3);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v80 = (634) + (gea::float64Product((68) * (0.5)));
v81 = static_cast<long long>((14)) + (9);
if (!(b40)) goto block17;
v5 = (gea_global_decl_f6_61->bgHeader);
goto block18;
block17:
v5 = (gea_global_decl_f6_61->textOnDark);
block18:
{
long long v6;
bool b41;
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, v80, v81, (12), (1), (1), v5, ("BANK B"));
b41 = (((gea_arg_0->bypass)) != 0LL);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b41)) goto block20;
v6 = (gea_global_decl_f6_61->accentRed);
goto block21;
block20:
{
long long v7;
if (!(((gea_arg_0->hoverTarget)) == 302LL)) goto block23;
v7 = (gea_global_decl_f6_61->knobBody);
goto block24;
block23:
v7 = (gea_global_decl_f6_61->bgPanel);
block24:
v6 = v7;
}
block21:
{
long long v8;
gea_body_fn_decl_f5_414(gea_arg_1, (768), (14), (114), (30), (6), v6);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b41)) goto block26;
v8 = (gea_global_decl_f6_61->accentOrangeBright);
goto block27;
block26:
v8 = (gea_global_decl_f6_61->borderSubtle);
block27:
{
long long v9;
long long v96;
double v98;
gea_body_fn_decl_f5_452(gea_arg_1, (768), (14), (114), (30), (6), (1.25), v8);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v96 = static_cast<long long>((768)) + (16);
v98 = (14) + (gea::float64Product((30) * (0.5)));
if (!(b41)) goto block29;
v9 = (gea_global_decl_f6_61->textOnDark);
goto block30;
block29:
v9 = (gea_global_decl_f6_61->accentOrange);
block30:
{
std::string v10;
long long v102;
long long v103;
long long v104;
gea_body_fn_decl_f5_531(gea_arg_1, v96, v98, (4.5), v9);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v102 = static_cast<long long>((768)) + (66);
v103 = static_cast<long long>((14)) + (9);
v104 = gea_global_decl_f6_61->textOnDark;
if (!(b41)) goto block32;
gea::detail::assignString(v10, ("BYPASSED"));
goto block33;
block32:
gea::detail::assignString(v10, ("ACTIVE"));
block33:
{
long long v11;
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, v102, v103, (12), (1), (1), v104, std::move(v10));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (18), (74), (248), (128), (10), (gea_global_decl_f6_61->bgPanel));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (18), (74), (248), (128), (10), (1), (gea_global_decl_f6_61->borderSubtle));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (static_cast<long long>((18)) + (14)), (static_cast<long long>((74)) + (11)), (10), (0), (1), (gea_global_decl_f6_61->textMutedOnDark), ("CLOCK & RATE"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (32), (104), (106), (44), (6), (gea_global_decl_f6_61->bgPanelInset));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (32), (104), (106), (44), (6), (1), (gea_global_decl_f6_61->borderSubtle));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (static_cast<long long>((32)) + (8)), (static_cast<long long>((104)) + (5)), (9), (0), (0), (gea_global_decl_f6_61->textMutedOnDark), ("BPM"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_758(gea_arg_1, ((32) + (gea::float64Product((106) * (0.5)))), (static_cast<long long>((104)) + (18)), (17), (1), (1), (gea_global_decl_f6_61->textOnDark), (gea_arg_0->bpm), (0));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(((gea_arg_0->hoverTarget)) == 303LL)) goto block35;
v11 = (gea_global_decl_f6_61->knobBody);
goto block36;
block35:
v11 = (gea_global_decl_f6_61->bgPanelInset);
block36:
{
long long v12;
gea_body_fn_decl_f5_414(gea_arg_1, (148), (104), (104), (44), (6), v11);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(((gea_arg_0->hoverTarget)) == 303LL)) goto block38;
v12 = (gea_global_decl_f6_61->accentOrange);
goto block39;
block38:
v12 = (gea_global_decl_f6_61->borderSubtle);
block39:
{
long long v147;
long long v148;
long long v149;
long long v150;
long long b9;
long long v162;
long long v163;
long long v164;
long long v165;
bool v166;
long long v167;
gea_body_fn_decl_f5_452(gea_arg_1, (148), (104), (104), (44), (6), (1.2), v12);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (static_cast<long long>((148)) + (8)), (static_cast<long long>((104)) + (5)), (9), (0), (0), (gea_global_decl_f6_61->textMutedOnDark), ("DIVISION"));
gea_body_fn_decl_f0_164_stable_borrow(gea_arg_1, (gea_arg_0->divisionIndex), ((148) + (gea::float64Product((104) * (0.5)))), (static_cast<long long>((104)) + (19)), (gea_global_decl_f6_61->accentOrangeBright));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (static_cast<long long>((18)) + (16)), (static_cast<long long>((162)) + (7)), (10), (0), (1), (gea_global_decl_f6_61->textMutedOnDark), ("STEPS"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (148), (162), (30), (26), (5), (gea_global_decl_f6_61->bgPanelInset));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (148), (162), (30), (26), (5), (1), (gea_global_decl_f6_61->borderSubtle));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, ((148) + (gea::float64Product((30) * (0.5)))), (static_cast<long long>((162)) + (6)), (14), (1), (1), (gea_global_decl_f6_61->textOnDark), ("-"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v147 = (static_cast<long long>((148)) + (30)) + (22);
v148 = static_cast<long long>((162)) + (6);
v149 = gea_global_decl_f6_61->accentOrangeBright;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v150 = gea_body_fn_decl_f1_499(gea_arg_0);
gea_body_fn_decl_f5_758(gea_arg_1, v147, v148, (14), (1), (1), v149, v150, (0));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (222), (162), (30), (26), (5), (gea_global_decl_f6_61->bgPanelInset));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (222), (162), (30), (26), (5), (1), (gea_global_decl_f6_61->borderSubtle));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, ((222) + (gea::float64Product((30) * (0.5)))), (static_cast<long long>((162)) + (6)), (14), (1), (1), (gea_global_decl_f6_61->textOnDark), ("+"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (282), (74), (600), (128), (10), (gea_global_decl_f6_61->bgPanel));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (282), (74), (600), (128), (10), (1), (gea_global_decl_f6_61->borderSubtle));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (static_cast<long long>((282)) + (16)), (static_cast<long long>((74)) + (11)), (10), (0), (1), (gea_global_decl_f6_61->textMutedOnDark), ("MODULATION & DYNAMICS"));
b9 = (0);
v162 = static_cast<long long>((25)) + (6);
v163 = static_cast<long long>((25)) - (4);
v164 = static_cast<long long>((25)) - (5);
v165 = static_cast<long long>((25)) - (5);
v166 = b41;
v167 = static_cast<long long>((74)) + (26);
block40:
if (!(((b9)) < 4LL)) goto block44;
{
bool v13;
double b16;
long long b17;
double b18;
bool v176;
b16 = (gea_body_fn_decl_f3_268((b9)));
b17 = (146);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b18 = (gea_body_fn_decl_f1_1055(gea_arg_0, (b9)));
v176 = (gea_arg_0->activeDragKnob) == (b9);
if (!(v176)) goto block46;
v13 = v176;
goto block47;
block46:
v13 = ((gea_arg_0->hoverTarget) == ((10) + (b9)));
block47:
{
bool b14;
double b15;
b14 = v13;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_563(gea_arg_1, (b16), (b17), v162, (2.356194490192345), ((2.356194490192345) + (4.71238898038469)), (4.5), (gea_global_decl_f6_61->knobTrack));
b15 = ((2.356194490192345) + (gea::float64Product((4.71238898038469) * (b18))));
if (!((b18) > (0.005))) goto block50;
{
long long v14;
double v190;
long long v191;
long long v192;
double v193;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v190 = b16;
v191 = b17;
v192 = static_cast<long long>((25)) + (6);
v193 = b15;
if (!(b41)) goto block52;
v14 = (gea_global_decl_f6_61->textMutedOnDark);
goto block53;
block52:
{
long long v15;
if (!(b14)) goto block55;
v15 = (gea_global_decl_f6_61->accentOrangeBright);
goto block56;
block55:
v15 = (gea_global_decl_f6_61->accentOrange);
block56:
v14 = v15;
}
block53:
gea_body_fn_decl_f5_563(gea_arg_1, v190, v191, v192, (2.356194490192345), v193, (4.5), v14);
}
block50:
{
long long v16;
double v205;
double v207;
double b10;
long long v210;
double v212;
double b11;
double v215;
double v217;
double b12;
long long v220;
double v222;
double b13;
double v225;
double v226;
double v227;
double v228;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_531(gea_arg_1, (b16), (b17), (25), (gea_global_decl_f6_61->knobBody));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_531(gea_arg_1, (b16), (b17), v163, (gea_global_decl_f6_61->knobInner));
v205 = b16;
v207 = gea::host::Math::detail::cos_invoke(nullptr, static_cast<double>((b15)));
b10 = (v205 + (gea::float64Product(v207 * (8))));
v210 = b17;
v212 = gea::host::Math::detail::sin_invoke(nullptr, static_cast<double>((b15)));
b11 = (v210 + (gea::float64Product(v212 * (8))));
v215 = b16;
v217 = gea::host::Math::detail::cos_invoke(nullptr, static_cast<double>((b15)));
b12 = (v215 + (gea::float64Product(v217 * v164)));
v220 = b17;
v222 = gea::host::Math::detail::sin_invoke(nullptr, static_cast<double>((b15)));
b13 = (v220 + (gea::float64Product(v222 * v165)));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v225 = b10;
v226 = b11;
v227 = b12;
v228 = b13;
if (!(v166)) goto block58;
v16 = (gea_global_decl_f6_61->textMutedOnDark);
goto block59;
block58:
v16 = (gea_global_decl_f6_61->accentOrangeBright);
block59:
gea_body_fn_decl_f5_493(gea_arg_1, v225, v226, v227, v228, (2.8), v16);
gea_body_fn_decl_f0_281_stable_borrow(gea_arg_1, (b9), (b16), v167, (gea_global_decl_f6_61->textMutedOnDark));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_758(gea_arg_1, (b16), (((b17) + (25)) + (13)), (12), (1), (1), (gea_global_decl_f6_61->textOnDark), (gea::float64Product((b18) * (100))), (37));
b9 = ((b9) + 1);
goto block40;
}
}
}
block44:
{
std::string v17;
long long v245;
long long v246;
long long v247;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (18), (218), (864), (184), (10), (gea_global_decl_f6_61->bgPanel));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (18), (218), (864), (184), (10), (1), (gea_global_decl_f6_61->borderSubtle));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v245 = static_cast<long long>((18)) + (16);
v246 = static_cast<long long>((218)) + (12);
v247 = gea_global_decl_f6_61->textOnDark;
if (!(((gea_arg_0->selectedBank)) == 0LL)) goto block61;
gea::detail::assignString(v17, ("STEP SEQUENCER  //  BANK A"));
goto block62;
block61:
gea::detail::assignString(v17, ("STEP SEQUENCER  //  BANK B"));
block62:
{
long long b0;
double v259;
long long v260;
long long v261;
long long v262;
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, v245, v246, (11), (0), (1), v247, std::move(v17));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, ((static_cast<long long>((18)) + (864)) - (16)), (static_cast<long long>((218)) + (13)), (10), (2), (0), (gea_global_decl_f6_61->textMutedOnDark), ("CLICK STEP: MUTE / ACTIVE / STACCATO  |  CLICK GAP: TIE BRIDGE"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (static_cast<long long>((34)) - (8)), (static_cast<long long>((256)) - (8)), (static_cast<long long>((832)) + (16)), (static_cast<long long>((92)) + (8)), (8), (gea_global_decl_f6_61->bgPanelInset));
b0 = (4);
v259 = (8) * (0.5);
v260 = static_cast<long long>((256)) - (4);
v261 = static_cast<long long>((256)) + (74);
v262 = v261 + (14);
block63:
if (!(((b0)) < 16LL)) goto block67;
{
double v266;
double b1;
v266 = gea_body_fn_decl_f3_378((b0));
b1 = (v266 - v259);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_493(gea_arg_1, (b1), v260, (b1), v262, (1), (gea_global_decl_f6_61->beatDivider));
b0 = ((b0) + (4));
goto block63;
}
block67:
{
long long b42;
long long b2;
long long v278;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b42 = (gea_body_fn_decl_f1_499(gea_arg_0));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_604(gea_arg_1, (static_cast<long long>((34)) - (8)), (static_cast<long long>((256)) - (8)), (static_cast<long long>((832)) + (16)), (static_cast<long long>((92)) + (18)));
b2 = (0);
v278 = b42;
block68:
if (!(((b2)) < 16LL)) goto block72;
{
double b3;
b3 = (gea_body_fn_decl_f3_378((b2)));
if (!((b2) < v278)) goto block73;
goto block74;
block69:
b2 = ((b2) + 1);
goto block68;
block73:
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (b3), (256), (44.5), (74), (5), (gea_global_decl_f6_61->stepOutFill));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (b3), (256), (44.5), (74), (5), (1), (gea_global_decl_f6_61->stepOutBorder));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_493(gea_arg_1, ((b3) + (6)), ((static_cast<long long>((256)) + (74)) - (6)), (((b3) + (44.5)) - (6)), (static_cast<long long>((256)) + (6)), (1.2), (gea_global_decl_f6_61->stepOutHatch));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_493(gea_arg_1, ((b3) + (16)), ((static_cast<long long>((256)) + (74)) - (6)), (((b3) + (44.5)) - (6)), (static_cast<long long>((256)) + (18)), (1), (gea_global_decl_f6_61->stepOutHatch));
goto block69;
block74:
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (b3), (256), (44.5), (74), (5), (gea_global_decl_f6_61->stepMutedFill));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (b3), (256), (44.5), (74), (5), (1), (gea_global_decl_f6_61->stepMutedBorder));
goto block69;
}
block72:
{
long long b19;
long long v314;
b19 = (0);
v314 = b42;
block76:
if (!(((b19)) < 16LL)) goto block80;
{
double b36;
bool b37;
long long b38;
b36 = (gea_body_fn_decl_f3_378((b19)));
b37 = ((b19) < v314);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b38 = (gea_body_fn_decl_f1_610(gea_arg_0, (b19)));
if (!(!(b37))) goto block82;
block77:
b19 = ((b19) + 1);
goto block76;
block82:
{
bool v18;
v18 = (((b38)) == 0LL);
if (v18) goto block77;
{
bool v19;
bool b34;
long long v332;
bool b35;
bool v337;
b34 = (((b38)) == 2LL);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v332 = gea_body_fn_decl_f1_913(gea_arg_0, (b19));
b35 = ((v332) != 0LL);
v337 = ((b19) + (1)) < (b42);
if (!(v337)) goto block88;
{
long long v339;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v339 = gea_body_fn_decl_f1_768(gea_arg_0, (b19));
v19 = ((v339) != 0LL);
goto block89;
}
block88:
v19 = v337;
block89:
{
bool v20;
if (!(v19)) goto block91;
{
long long v343;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v343 = gea_body_fn_decl_f1_610(gea_arg_0, ((b19) + (1)));
v20 = ((v343) != 0LL);
goto block92;
}
block91:
v20 = v19;
block92:
{
bool v21;
bool b33;
bool v346;
b33 = v20;
v346 = ((b19)) > 0LL;
if (!(v346)) goto block94;
{
long long v349;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v349 = gea_body_fn_decl_f1_768(gea_arg_0, ((b19) - (1)));
v21 = ((v349) != 0LL);
goto block95;
}
block94:
v21 = v346;
block95:
{
bool v22;
if (!(v21)) goto block97;
{
long long v353;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v353 = gea_body_fn_decl_f1_610(gea_arg_0, ((b19) - (1)));
v22 = ((v353) != 0LL);
goto block98;
}
block97:
v22 = v21;
block98:
{
long long v23;
bool b32;
b32 = v22;
if (!(b34)) goto block100;
v23 = (static_cast<long long>((256)) + (6));
goto block101;
block100:
v23 = (static_cast<long long>((256)) + (16));
block101:
{
long long v24;
long long b30;
long long b31;
b30 = v23;
b31 = (((static_cast<long long>((256)) + (74)) - (6)) - (b30));
if (!(b41)) goto block103;
v24 = (gea_global_decl_f6_61->textMutedOnDark);
goto block104;
block103:
{
long long v25;
if (!(b35)) goto block106;
v25 = (gea_global_decl_f6_61->stepStaccatoFill);
goto block107;
block106:
{
long long v26;
if (!(b34)) goto block109;
v26 = (gea_global_decl_f6_61->stepAccentFill);
goto block110;
block109:
v26 = (gea_global_decl_f6_61->stepActiveFill);
block110:
v25 = v26;
}
block107:
v24 = v25;
}
block104:
{
bool v27;
long long b29;
bool v369;
b29 = v24;
v369 = b35;
if (!(v369)) goto block112;
v27 = (!(b33));
goto block113;
block112:
v27 = v369;
block113:
if (!(v27)) goto block118;
{
bool v28;
v28 = (!(b32));
if (!(v28)) goto block118;
{
double b20;
b20 = (gea::float64Product((44.5) * (0.56)));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, ((b36) + (4)), ((b30) + (6)), (b20), ((b31) - (6)), (4), (b29));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_341(gea_arg_1, ((((b36) + (4)) + (b20)) + (2)), (static_cast<long long>((256)) + (10)), (((44.5) - (b20)) - (10)), (static_cast<long long>((74)) - (20)), (gea_global_decl_f6_61->stepStaccatoGap));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_531(gea_arg_1, (((b36) + (4)) + (gea::float64Product((b20) * (0.5)))), (static_cast<long long>((256)) + (11)), (2.5), (gea_global_decl_f6_61->accentAmber));
goto block77;
}
}
block118:
{
long long v29;
if (!(b32)) goto block121;
v29 = (0);
goto block122;
block121:
v29 = (4);
block122:
{
long long v30;
long long b28;
b28 = v29;
if (!(b33)) goto block124;
v30 = (0);
goto block125;
block124:
v30 = (4);
block125:
{
long long v32;
long long b25;
double b26;
double b27;
double v410;
long long v411;
double v412;
long long v413;
b25 = v30;
b26 = ((b36) + (b28));
b27 = (((44.5) - (b28)) - (b25));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v410 = b26;
v411 = b30;
v412 = b27;
v413 = b31;
if (b33) goto block129;
{
bool v31;
v31 = (b32);
if (v31) goto block129;
v32 = (4);
goto block131;
}
block129:
v32 = (2);
block131:
gea_body_fn_decl_f5_414(gea_arg_1, v410, v411, v412, v413, v32, (b29));
if (!(b33)) goto block77;
{
long long v33;
long long v420;
bool b24;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v420 = gea_body_fn_decl_f1_610(gea_arg_0, ((b19) + (1)));
b24 = ((v420) == 2LL);
if (!(b24)) goto block136;
v33 = (static_cast<long long>((256)) + (6));
goto block137;
block136:
v33 = (static_cast<long long>((256)) + (16));
block137:
{
long long v34;
long long b23;
b23 = v33;
if (!((b30) > (b23))) goto block139;
v34 = (b30);
goto block140;
block139:
v34 = (b23);
block140:
{
long long v35;
long long b21;
long long b22;
double v436;
long long v437;
long long v438;
long long v439;
b21 = v34;
b22 = (((static_cast<long long>((256)) + (74)) - (6)) - (b21));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v436 = ((b36) + (44.5)) - (2);
v437 = b21;
v438 = static_cast<long long>((8)) + (4);
v439 = b22;
if (!(b41)) goto block142;
v35 = (gea_global_decl_f6_61->textMutedOnDark);
goto block143;
block142:
v35 = (gea_global_decl_f6_61->stepTieBridge);
block143:
gea_body_fn_decl_f5_341(gea_arg_1, v436, v437, v438, v439, v35);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v449 = ((b21) + (gea::float64Product((b22) * (0.5))));
gea_body_fn_decl_f5_493(gea_arg_1, ((b36) + (gea::float64Product((44.5) * (0.5)))), v449, ((((b36) + (44.5)) + (8)) + (gea::float64Product((44.5) * (0.5)))), v449, (2), (gea_global_decl_f6_61->textOnDark));
}
goto block77;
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
block80:
{
long long b5;
long long v460;
long long v461;
long long v462;
b5 = (0);
v460 = b42;
v461 = static_cast<long long>((256)) + (74);
v462 = v461 + (5);
block144:
if (!(((b5)) < 16LL)) goto block148;
{
bool v36;
double b7;
bool b8;
bool v471;
b7 = (gea_body_fn_decl_f3_378((b5)));
b8 = ((b5) < v460);
v471 = (b5) == (gea_arg_0->playheadStep);
if (!(v471)) goto block150;
v36 = (b8);
goto block151;
block150:
v36 = v471;
block151:
{
bool b6;
b6 = v36;
if (!(b6)) goto block154;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, ((b7) - (1)), (static_cast<long long>((256)) - (1)), ((44.5) + (2)), (static_cast<long long>((74)) + (2)), (6), (2.2), (gea_global_decl_f6_61->playheadRing));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v482 = ((b7) + (gea::float64Product((44.5) * (0.5))));
gea_body_fn_decl_f5_493(gea_arg_1, v482, (static_cast<long long>((256)) - (6)), v482, ((static_cast<long long>((256)) + (74)) + (4)), (2), (gea_global_decl_f6_61->playheadLine));
}
block154:
{
long long v37;
double v492;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v492 = (b7) + (gea::float64Product((44.5) * (0.5)));
if (!(b6)) goto block156;
v37 = (1);
goto block157;
block156:
v37 = (0);
block157:
{
long long v38;
if (!(b6)) goto block159;
v38 = (gea_global_decl_f6_61->accentOrangeBright);
goto block160;
block159:
{
long long v39;
if (!(b8)) goto block162;
v39 = (gea_global_decl_f6_61->textMutedOnDark);
goto block163;
block162:
v39 = (gea_global_decl_f6_61->stepOutHatch);
block163:
v38 = v39;
}
block160:
gea_body_fn_decl_f5_758(gea_arg_1, v492, v462, (9), (1), v37, v38, ((b5) + (1)), (0));
b5 = ((b5) + 1);
goto block144;
}
}
}
}
block148:
{
long long b43;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_636(gea_arg_1);
b43 = ((static_cast<long long>((218)) + (184)) - (22));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (34), ((b43) + (1)), (14), (10), (2), (gea_global_decl_f6_61->stepMutedFill));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (34), ((b43) + (1)), (14), (10), (2), (1), (gea_global_decl_f6_61->stepMutedBorder));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (54), ((b43) + (1)), (10), (0), (0), (gea_global_decl_f6_61->textMutedOnDark), ("MUTED"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (118), ((b43) + (1)), (14), (10), (2), (gea_global_decl_f6_61->stepActiveFill));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (138), ((b43) + (1)), (10), (0), (0), (gea_global_decl_f6_61->textMutedOnDark), ("ACTIVE"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (208), ((b43) + (1)), (24), (10), (2), (gea_global_decl_f6_61->stepTieBridge));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v524 = ((b43) + (6));
gea_body_fn_decl_f5_493(gea_arg_1, (212), v524, (228), v524, (1.5), (gea_global_decl_f6_61->textOnDark));
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (238), ((b43) + (1)), (10), (0), (0), (gea_global_decl_f6_61->textMutedOnDark), ("TIED PHRASE"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (346), ((b43) + (1)), (9), (10), (2), (gea_global_decl_f6_61->stepStaccatoFill));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_341(gea_arg_1, (356), ((b43) + (1)), (6), (10), (gea_global_decl_f6_61->stepStaccatoGap));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (368), ((b43) + (1)), (10), (0), (0), (gea_global_decl_f6_61->textMutedOnDark), ("STACCATO CUT"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_452(gea_arg_1, (486), ((b43) + (1)), (14), (10), (2), (1.5), (gea_global_decl_f6_61->playheadRing));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (506), ((b43) + (1)), (10), (0), (0), (gea_global_decl_f6_61->textMutedOnDark), ("PLAYHEAD"));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_414(gea_arg_1, (596), ((b43) + (1)), (14), (10), (2), (gea_global_decl_f6_61->stepOutFill));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_493(gea_arg_1, (597), ((b43) + (10)), (609), ((b43) + (2)), (1), (gea_global_decl_f6_61->stepOutHatch));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f5_656_stable_borrow(gea_arg_1, (616), ((b43) + (1)), (10), (0), (0), (gea_global_decl_f6_61->textMutedOnDark), ("OUT OF LENGTH"));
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
void gea_body_fn_decl_f0_364(gea::Ref<gea_class_decl_f1_97> gea_arg_0, gea::Ref<gea_class_decl_f5_97> gea_arg_1) {
return gea_body_fn_decl_f0_364_stable_borrow(gea_arg_0, gea_arg_1);
}
long long gea_body_fn_decl_f2_101(double gea_arg_0, double gea_arg_1) {
bool v2;
v2 = gea_body_fn_decl_f3_443((gea_arg_0), (gea_arg_1), (560), (14), (68), (30));
if (!(v2)) goto block3;
return (300);
block3:
{
bool v5;
v5 = gea_body_fn_decl_f3_443((gea_arg_0), (gea_arg_1), (634), (14), (68), (30));
if (!(v5)) goto block6;
return (301);
block6:
{
bool v8;
v8 = gea_body_fn_decl_f3_443((gea_arg_0), (gea_arg_1), (768), (14), (114), (30));
if (!(v8)) goto block9;
return (302);
block9:
{
bool v11;
v11 = gea_body_fn_decl_f3_443((gea_arg_0), (gea_arg_1), (148), (104), (104), (44));
if (!(v11)) goto block12;
return (303);
block12:
{
bool v14;
v14 = gea_body_fn_decl_f3_443((gea_arg_0), (gea_arg_1), (148), (162), (30), (26));
if (!(v14)) goto block15;
return (304);
block15:
{
bool v17;
v17 = gea_body_fn_decl_f3_443((gea_arg_0), (gea_arg_1), (222), (162), (30), (26));
if (!(v17)) goto block18;
return (305);
block18:
{
long long b2;
double v18;
double v19;
double v20;
long long v21;
b2 = (0);
v18 = gea_arg_0;
v19 = gea_arg_1;
v20 = v19 - (146);
v21 = static_cast<long long>((25)) + (10);
block19:
if (!(((b2)) < 4LL)) goto block23;
{
double b3;
double b4;
double b5;
long long b6;
b3 = (gea_body_fn_decl_f3_268((b2)));
b4 = (v18 - (b3));
b5 = v20;
b6 = v21;
if (((gea::float64Product((b4) * (b4))) + (gea::float64Product((b5) * (b5)))) <= ((b6) * (b6))) goto block24;
b2 = ((b2) + 1);
goto block19;
block24:
return ((10) + (b2));
}
block23:
{
long long b1;
long long v43;
double v44;
double v45;
b1 = (0);
v43 = static_cast<long long>((16)) - (1);
v44 = gea_arg_0;
v45 = gea_arg_1;
block27:
if (!((b1) < v43)) goto block31;
{
double v49;
bool v50;
v49 = gea_body_fn_decl_f3_398((b1));
v50 = gea_body_fn_decl_f3_443(v44, v45, v49, (268), (16), (50));
if (v50) goto block32;
b1 = ((b1) + 1);
goto block27;
block32:
return ((200) + (b1));
}
block31:
{
long long b0;
double v55;
double v56;
b0 = (0);
v55 = gea_arg_0;
v56 = gea_arg_1;
block35:
if (!(((b0)) < 16LL)) goto block39;
{
double v60;
bool v61;
v60 = gea_body_fn_decl_f3_378((b0));
v61 = gea_body_fn_decl_f3_443(v55, v56, v60, (256), (44.5), (74));
if (v61) goto block40;
b0 = ((b0) + 1);
goto block35;
block40:
return ((100) + (b0));
}
block39:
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
long long gea_body_fn_decl_f2_307_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
long long b0;
b0 = (gea_body_fn_decl_f2_101((gea_arg_1), (gea_arg_2)));
gea_arg_0->hoverTarget = (b0);
if (!(((b0)) == 300LL)) goto block3;
if (!(((gea_arg_0->selectedBank)) != 0LL)) goto block6;
gea_arg_0->selectedBank = (0);
gea_arg_0->lastChangedParam = (10);
gea_arg_0->lastChangedValue = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0);
block6:
return (1);
block3:
if (!(((b0)) == 301LL)) goto block9;
if (!(((gea_arg_0->selectedBank)) != 1LL)) goto block12;
gea_arg_0->selectedBank = (1);
gea_arg_0->lastChangedParam = (10);
gea_arg_0->lastChangedValue = (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0);
block12:
return (1);
block9:
if (!(((b0)) == 302LL)) goto block15;
{
long long v0;
if (!(((gea_arg_0->bypass)) != 0LL)) goto block17;
v0 = (0);
goto block18;
block17:
v0 = (1);
block18:
gea_arg_0->bypass = v0;
gea_arg_0->lastChangedParam = (11);
gea_arg_0->lastChangedValue = (gea_arg_0->bypass);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0);
return (1);
}
block15:
if (!(((b0)) == 303LL)) goto block21;
gea_arg_0->divisionIndex = (gea::integerRemainder(((gea_arg_0->divisionIndex) + (1)), (6)));
gea_arg_0->lastChangedParam = (12);
gea_arg_0->lastChangedValue = (gea_arg_0->divisionIndex);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0);
return (1);
block21:
if (!(((b0)) == 304LL)) goto block24;
{
long long v32;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v32 = gea_body_fn_decl_f1_499(gea_arg_0);
gea_body_fn_decl_f1_520(gea_arg_0, (v32 - (1)));
return (1);
}
block24:
if (!(((b0)) == 305LL)) goto block27;
{
long long v36;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v36 = gea_body_fn_decl_f1_499(gea_arg_0);
gea_body_fn_decl_f1_520(gea_arg_0, (v36 + (1)));
return (1);
}
block27:
if (!(((b0)) >= 10LL)) goto block33;
{
bool v1;
v1 = ((b0) < (static_cast<long long>((10)) + (4)));
if (!(v1)) goto block33;
{
long long b1;
double v48;
b1 = ((b0) - (10));
gea_arg_0->activeDragKnob = (b1);
gea_arg_0->dragStartY = (gea_arg_2);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v48 = gea_body_fn_decl_f1_1055(gea_arg_0, (b1));
gea_arg_0->dragStartValue = v48;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0);
return (1);
}
}
block33:
if (!(((b0)) >= 200LL)) goto block39;
{
bool v2;
v2 = ((b0) < ((static_cast<long long>((200)) + (16)) - (1)));
if (!(v2)) goto block39;
{
long long b2;
long long v58;
long long v59;
b2 = ((b0) - (200));
v58 = (b2) + (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v59 = gea_body_fn_decl_f1_499(gea_arg_0);
if (!(v58 < v59)) goto block42;
{
long long b3;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f1_768(gea_arg_0, (b2)));
if (!(((b3)) != 0LL)) goto block44;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_809(gea_arg_0, (b2), (0));
goto block45;
block44:
{
long long v67;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v67 = gea_body_fn_decl_f1_610(gea_arg_0, (b2));
if (!((v67) == 0LL)) goto block48;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_651(gea_arg_0, (b2), (1));
block48:
{
long long v72;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v72 = gea_body_fn_decl_f1_610(gea_arg_0, ((b2) + (1)));
if (!((v72) == 0LL)) goto block51;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_651(gea_arg_0, ((b2) + (1)), (1));
block51:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_809(gea_arg_0, (b2), (1));
}
}
block45:
return (1);
}
block42:
return (0);
}
}
block39:
if (!(((b0)) >= 100LL)) goto block57;
{
bool v3;
v3 = ((b0) < (static_cast<long long>((100)) + (16)));
if (!(v3)) goto block57;
{
long long b4;
long long v84;
long long v85;
b4 = ((b0) - (100));
v84 = b4;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v85 = gea_body_fn_decl_f1_499(gea_arg_0);
if (!(v84 >= v85)) goto block60;
return (0);
block60:
if (!((gea_arg_3) == (2))) goto block63;
{
long long v90;
long long v91;
v90 = (b4) + (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v91 = gea_body_fn_decl_f1_499(gea_arg_0);
if (!(v90 < v91)) goto block66;
{
long long v4;
long long v94;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v94 = gea_body_fn_decl_f1_768(gea_arg_0, (b4));
if (!((v94) != 0LL)) goto block68;
v4 = (0);
goto block69;
block68:
v4 = (1);
block69:
{
long long b5;
b5 = v4;
if (!((((b5)) != 0))) goto block74;
{
long long v99;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v99 = gea_body_fn_decl_f1_610(gea_arg_0, (b4));
if (!(((v99) == 0LL))) goto block74;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_651(gea_arg_0, (b4), (1));
}
block74:
if (!((((b5)) != 0))) goto block79;
{
long long v107;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v107 = gea_body_fn_decl_f1_610(gea_arg_0, ((b4) + (1)));
if (!(((v107) == 0LL))) goto block79;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_651(gea_arg_0, ((b4) + (1)), (1));
}
block79:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_809(gea_arg_0, (b4), (b5));
}
}
block66:
return (1);
}
block63:
{
long long b6;
long long b7;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b6 = (gea_body_fn_decl_f1_610(gea_arg_0, (b4)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b7 = (gea_body_fn_decl_f1_913(gea_arg_0, (b4)));
if (!(((b6)) == 0LL)) goto block81;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_651(gea_arg_0, (b4), (1));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_954(gea_arg_0, (b4), (0));
goto block82;
block81:
if (!(((b6)) == 1LL)) goto block87;
{
bool v5;
v5 = (((b7)) == 0LL);
if (!(v5)) goto block87;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_954(gea_arg_0, (b4), (1));
goto block82;
}
block87:
if (!(((b6)) == 1LL)) goto block93;
{
bool v6;
v6 = (((b7)) != 0LL);
if (!(v6)) goto block93;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_954(gea_arg_0, (b4), (0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_651(gea_arg_0, (b4), (2));
goto block82;
}
block93:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_651(gea_arg_0, (b4), (0));
block82:
return (1);
}
}
}
block57:
return (0);
}
long long gea_body_fn_decl_f2_307(gea::Ref<gea_class_decl_f1_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
return gea_body_fn_decl_f2_307_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
long long gea_body_fn_decl_f2_936_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0, double gea_arg_1, double gea_arg_2) {

if (!(((gea_arg_0->activeDragKnob)) >= 0LL)) goto block3;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1101(gea_arg_0, (gea_arg_0->activeDragKnob), ((gea_arg_0->dragStartValue) + (((gea_arg_0->dragStartY) - (gea_arg_2)) / (140))));
return (1);
block3:
{
long long b0;
b0 = (gea_body_fn_decl_f2_101((gea_arg_1), (gea_arg_2)));
if (!((b0) != (gea_arg_0->hoverTarget))) goto block6;
gea_arg_0->hoverTarget = (b0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0);
return (1);
block6:
return (0);
}
}
long long gea_body_fn_decl_f2_936(gea::Ref<gea_class_decl_f1_97> gea_arg_0, double gea_arg_1, double gea_arg_2) {
return gea_body_fn_decl_f2_936_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
long long gea_body_fn_decl_f2_1021_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0) {

if (!(((gea_arg_0->activeDragKnob)) >= 0LL)) goto block3;
gea_arg_0->activeDragKnob = (-(1));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0);
return (1);
block3:
return (0);
}
long long gea_body_fn_decl_f2_1021(gea::Ref<gea_class_decl_f1_97> gea_arg_0) {
return gea_body_fn_decl_f2_1021_stable_borrow(gea_arg_0);
}
long long gea_body_fn_decl_f2_1055_stable_borrow(const gea::Ref<gea_class_decl_f1_97>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
long long b0;
b0 = (gea_body_fn_decl_f2_101((gea_arg_1), (gea_arg_2)));
if (!(((b0)) >= 10LL)) goto block6;
{
bool v0;
v0 = ((b0) < (static_cast<long long>((10)) + (4)));
if (!(v0)) goto block6;
{
double v1;
long long b1;
b1 = ((b0) - (10));
if (!((gea_arg_3) < (0))) goto block8;
v1 = (0.04);
goto block9;
block8:
v1 = (-(0.04));
block9:
{
double b2;
long long v15;
double v17;
b2 = v1;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v15 = b1;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v17 = gea_body_fn_decl_f1_1055(gea_arg_0, (b1));
gea_body_fn_decl_f1_1101(gea_arg_0, v15, (v17 + (b2)));
return (1);
}
}
}
block6:
return (0);
}
long long gea_body_fn_decl_f2_1055(gea::Ref<gea_class_decl_f1_97> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
return gea_body_fn_decl_f2_1055_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
void gea_body_fn_decl_f4_58(const gea::Ref<gea_class_decl_f4_43>& gea_this) {
gea::Ref<gea_class_decl_f1_97> v0;
gea::Ref<gea_class_decl_f5_97> v1;
v0 = gea_global_decl_f1_97.construct();
gea_this->state = std::move(v0);
v1 = gea_global_decl_f5_97.construct();
gea_this->commands = std::move(v1);
return;
}
gea::Ref<gea_class_decl_f4_43> gea_body_fn_decl_f4_94() {

return (gea_global_decl_f4_43.construct());
}
double gea_body_fn_decl_f4_102_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

gea_body_fn_decl_f0_364_stable_borrow(static_cast<gea::Ref<gea_class_decl_f1_97>>(gea_arg_0->state), static_cast<gea::Ref<gea_class_decl_f5_97>>(gea_arg_0->commands));
gea_arg_0->state->dirty = (0);
return (gea_arg_0->commands->count);
}
double gea_body_fn_decl_f4_102(gea::Ref<gea_class_decl_f4_43> gea_arg_0) {
return gea_body_fn_decl_f4_102_stable_borrow(gea_arg_0);
}
double gea_body_fn_decl_f4_247_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {

return (gea_body_fn_decl_f2_307_stable_borrow(static_cast<gea::Ref<gea_class_decl_f1_97>>(gea_arg_0->state), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f4_247(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
return gea_body_fn_decl_f4_247_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
double gea_body_fn_decl_f4_273_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2) {

return (gea_body_fn_decl_f2_936_stable_borrow(static_cast<gea::Ref<gea_class_decl_f1_97>>(gea_arg_0->state), (gea_arg_1), (gea_arg_2)));
}
double gea_body_fn_decl_f4_273(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2) {
return gea_body_fn_decl_f4_273_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
double gea_body_fn_decl_f4_295_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_body_fn_decl_f2_1021_stable_borrow(static_cast<gea::Ref<gea_class_decl_f1_97>>(gea_arg_0->state)));
}
double gea_body_fn_decl_f4_295(gea::Ref<gea_class_decl_f4_43> gea_arg_0) {
return gea_body_fn_decl_f4_295_stable_borrow(gea_arg_0);
}
double gea_body_fn_decl_f4_309_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {

return (gea_body_fn_decl_f2_1055_stable_borrow(static_cast<gea::Ref<gea_class_decl_f1_97>>(gea_arg_0->state), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f4_309(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
return gea_body_fn_decl_f4_309_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
void gea_body_fn_decl_f4_335_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

gea_arg_0->state->bpm = (gea_arg_1);
if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0->state);
return;
}
void gea_body_fn_decl_f4_335(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_335_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f4_362_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

gea_arg_0->state->divisionIndex = (gea::bitwiseOr((gea_arg_1), (0)));
if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0->state);
return;
}
void gea_body_fn_decl_f4_362(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_362_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f4_392_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2) {

if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_1101(gea_arg_0->state, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2));
return;
}
void gea_body_fn_decl_f4_392(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2) {
return gea_body_fn_decl_f4_392_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
double gea_body_fn_decl_f4_418_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f1_1055(gea_arg_0->state, (gea::bitwiseOr((gea_arg_1), (0)))));
}
double gea_body_fn_decl_f4_418(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_418_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f4_440_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {
long long v0;
if (!((((gea_arg_1)) == ((gea_arg_1)) && ((gea_arg_1)) != 0))) goto block2;
v0 = (1);
goto block3;
block2:
v0 = (0);
block3:
gea_arg_0->state->selectedBank = v0;
if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0->state);
return;
}
void gea_body_fn_decl_f4_440(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_440_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f4_486_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {
long long v0;
if (!((((gea_arg_1)) == ((gea_arg_1)) && ((gea_arg_1)) != 0))) goto block2;
v0 = (1);
goto block3;
block2:
v0 = (0);
block3:
gea_arg_0->state->bypass = v0;
if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0->state);
return;
}
void gea_body_fn_decl_f4_486(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_486_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f4_532_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

gea_arg_0->state->playheadStep = (gea::bitwiseOr((gea_arg_1), (0)));
if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_480(gea_arg_0->state);
return;
}
void gea_body_fn_decl_f4_532(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_532_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f4_562_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_520(gea_arg_0->state, (gea::bitwiseOr((gea_arg_1), (0))));
return;
}
void gea_body_fn_decl_f4_562(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_562_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
double gea_body_fn_decl_f4_584_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f1_499(gea_arg_0->state));
}
double gea_body_fn_decl_f4_584(gea::Ref<gea_class_decl_f4_43> gea_arg_0) {
return gea_body_fn_decl_f4_584_stable_borrow(gea_arg_0);
}
double gea_body_fn_decl_f4_599_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f1_610(gea_arg_0->state, (gea::bitwiseOr((gea_arg_1), (0)))));
}
double gea_body_fn_decl_f4_599(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_599_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
double gea_body_fn_decl_f4_621_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f1_768(gea_arg_0->state, (gea::bitwiseOr((gea_arg_1), (0)))));
}
double gea_body_fn_decl_f4_621(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_621_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
double gea_body_fn_decl_f4_643_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f1_913(gea_arg_0->state, (gea::bitwiseOr((gea_arg_1), (0)))));
}
double gea_body_fn_decl_f4_643(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f4_643_stable_borrow(gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f4_665_stable_borrow(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) {

if ((gea_arg_1) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_1) >= (16));
if (v0) goto block4;
if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_651(gea_arg_0->state, (gea::bitwiseOr((gea_arg_1), (0))), (gea::bitwiseOr((gea_arg_2), (0))));
if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_809(gea_arg_0->state, (gea::bitwiseOr((gea_arg_1), (0))), (gea::bitwiseOr((gea_arg_3), (0))));
if (!(static_cast<bool>(gea_arg_0->state))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f1_954(gea_arg_0->state, (gea::bitwiseOr((gea_arg_1), (0))), (gea::bitwiseOr((gea_arg_4), (0))));
return;
}
block4:
return;
}
void gea_body_fn_decl_f4_665(gea::Ref<gea_class_decl_f4_43> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) {
return gea_body_fn_decl_f4_665_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4));
}
[[maybe_unused]] void gea_body_region_node_f4_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f4_43>()> v0;
gea::CallableObject<double()> v1;
gea::CallableObject<double()> v2;
gea::CallableObject<gea::Ref<gea_class_decl_f4_43>()> v3;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v4;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v5;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> v6;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> v7;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double)> v8;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v9;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> v10;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double, double)> v11;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double)> v12;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v13;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double, double)> v14;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> v15;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> v16;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double, double)> v17;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> v18;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> v19;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v20;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> v21;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v22;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> v23;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)> v24;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v25;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> v26;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> v27;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)> v28;
gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double, double, double, double)> v29;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v30;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v31;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v32;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v33;
gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)> v34;
gea::Ref<gea_record_type_296> v35;
gea::CallableObject<double()> v36;
double v37;
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f4_43>()>{&gea_construct_decl_f4_43_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f4_43>()};
gea_global_decl_f4_43 = std::move(v0);
v1 = gea::CallableObject<double()>{&gea_body_fn_decl_f4_82_thunk, nullptr};
v2 = gea::CallableObject<double()>{&gea_body_fn_decl_f4_88_thunk, nullptr};
v3 = gea::CallableObject<gea::Ref<gea_class_decl_f4_43>()>{&gea_body_fn_decl_f4_94_thunk, nullptr};
v4 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_102_thunk, nullptr};
v5 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_134_thunk, nullptr};
v6 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_148_thunk, nullptr};
v7 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_167_thunk, nullptr};
v8 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double)>{&gea_body_fn_decl_f4_186_thunk, nullptr};
v9 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_214_thunk, nullptr};
v10 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_228_thunk, nullptr};
v11 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double, double)>{&gea_body_fn_decl_f4_247_thunk, nullptr};
v12 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double)>{&gea_body_fn_decl_f4_273_thunk, nullptr};
v13 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_295_thunk, nullptr};
v14 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double, double, double)>{&gea_body_fn_decl_f4_309_thunk, nullptr};
v15 = gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_335_thunk, nullptr};
v16 = gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_362_thunk, nullptr};
v17 = gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double, double)>{&gea_body_fn_decl_f4_392_thunk, nullptr};
v18 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_418_thunk, nullptr};
v19 = gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_440_thunk, nullptr};
v20 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_472_thunk, nullptr};
v21 = gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_486_thunk, nullptr};
v22 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_518_thunk, nullptr};
v23 = gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_532_thunk, nullptr};
v24 = gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_562_thunk, nullptr};
v25 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_584_thunk, nullptr};
v26 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_599_thunk, nullptr};
v27 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_621_thunk, nullptr};
v28 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>, double)>{&gea_body_fn_decl_f4_643_thunk, nullptr};
v29 = gea::CallableObject<void(gea::Ref<gea_class_decl_f4_43>, double, double, double, double)>{&gea_body_fn_decl_f4_665_thunk, nullptr};
v30 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_742_thunk, nullptr};
v31 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_756_thunk, nullptr};
v32 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_770_thunk, nullptr};
v33 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_784_thunk, nullptr};
v34 = gea::CallableObject<double(gea::Ref<gea_class_decl_f4_43>)>{&gea_body_fn_decl_f4_798_thunk, nullptr};
v35 = gea::makeRef<gea_record_type_296>();
v35->baseWidth = std::move(v1);
v35->baseHeight = std::move(v2);
v35->createSlot = std::move(v3);
v35->renderFrame = std::move(v4);
v35->getCommandCount = std::move(v5);
v35->getCommandOpcode = std::move(v6);
v35->getCommandColor = std::move(v7);
v35->getCommandParam = std::move(v8);
v35->getTextArenaLength = std::move(v9);
v35->getTextArenaChar = std::move(v10);
v35->pointerDown = std::move(v11);
v35->pointerMove = std::move(v12);
v35->pointerUp = std::move(v13);
v35->wheel = std::move(v14);
v35->setBpm = std::move(v15);
v35->setDivision = std::move(v16);
v35->setKnob = std::move(v17);
v35->getKnob = std::move(v18);
v35->setBank = std::move(v19);
v35->getBank = std::move(v20);
v35->setBypass = std::move(v21);
v35->getBypass = std::move(v22);
v35->setPlayhead = std::move(v23);
v35->setActiveLength = std::move(v24);
v35->getActiveLength = std::move(v25);
v35->getStepMode = std::move(v26);
v35->getStepTie = std::move(v27);
v35->getStepStaccato = std::move(v28);
v35->setStepState = std::move(v29);
v35->getDirty = std::move(v30);
v35->getRevision = std::move(v31);
v35->getLastChangedParam = std::move(v32);
v35->getLastChangedValue = std::move(v33);
v35->getDivision = std::move(v34);
gea_global_decl_f4_79 = std::move(v35);
v36 = gea::host::Math::random;
v37 = v36.callStable();
if (!(gea::integerBoundGreater(v37) < (-(1)))) goto block3;
{
gea::Ref<gea_record_type_296> v40;
gea::Ref<gea_class_decl_f4_43> b0;
gea::Ref<gea_record_type_296> v42;
gea::Ref<gea_record_type_296> v43;
gea::Ref<gea_record_type_296> v44;
gea::Ref<gea_record_type_296> v45;
gea::Ref<gea_record_type_296> v46;
gea::Ref<gea_record_type_296> v47;
gea::Ref<gea_record_type_296> v48;
gea::Ref<gea_record_type_296> v49;
gea::Ref<gea_record_type_296> v50;
gea::Ref<gea_record_type_296> v51;
gea::Ref<gea_record_type_296> v52;
gea::Ref<gea_record_type_296> v53;
gea::Ref<gea_record_type_296> v54;
double b1;
double v56;
gea::Ref<gea_record_type_296> v57;
long long v58;
double v59;
gea::Ref<gea_record_type_296> v60;
long long v61;
double v62;
gea::Ref<gea_record_type_296> v63;
double v64;
double v65;
gea::Ref<gea_record_type_296> v66;
long long v67;
double v68;
gea::Ref<gea_record_type_296> v69;
double v70;
double v71;
gea::Ref<gea_record_type_296> v72;
double v73;
double v74;
gea::Ref<gea_record_type_296> v75;
double v76;
double v77;
gea::Ref<gea_record_type_296> v78;
long long v79;
double v80;
gea::Ref<gea_record_type_296> v81;
double v82;
double v83;
gea::Ref<gea_record_type_296> v84;
long long v85;
double v86;
gea::Ref<gea_record_type_296> v87;
long long v88;
double v89;
gea::Ref<gea_record_type_296> v90;
long long v91;
double v92;
gea::Ref<gea_record_type_296> v93;
long long v94;
double v95;
gea::Ref<gea_record_type_296> v96;
long long v97;
double v98;
gea::Ref<gea_record_type_296> v99;
long long v100;
double v101;
gea::Ref<gea_record_type_296> v102;
long long v103;
double v104;
gea::Ref<gea_record_type_296> v105;
double v106;
double v107;
gea::Ref<gea_record_type_296> v108;
long long v109;
double v110;
gea::Ref<gea_record_type_296> v111;
double v112;
double v113;
gea::Ref<gea_record_type_296> v114;
long long v115;
double b2;
v40 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v40))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f4_94());
v42 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v42))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_335_stable_borrow(b0, (120));
v43 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v43))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_362_stable_borrow(b0, (3));
v44 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v44))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_392_stable_borrow(b0, (0), (0.5));
v45 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v45))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_440_stable_borrow(b0, (0));
v46 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v46))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_486_stable_borrow(b0, (0));
v47 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v47))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_532_stable_borrow(b0, (0));
v48 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v48))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_562_stable_borrow(b0, (12));
v49 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v49))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_665_stable_borrow(b0, (0), (1), (0), (0));
v50 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v50))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_247_stable_borrow(b0, (10), (10), (0));
v51 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v51))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_273_stable_borrow(b0, (12), (12));
v52 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v52))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_295_stable_borrow(b0);
v53 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v53))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_309_stable_borrow(b0, (10), (10), (1));
v54 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v54))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f4_102_stable_borrow(b0));
v56 = b1;
v57 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v57))) gea::host::throwGetPropertyOfNullish<void>();
v58 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_82(), 900LL);
v59 = v56 + v58;
v60 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v60))) gea::host::throwGetPropertyOfNullish<void>();
v61 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_88(), 420LL);
v62 = v59 + v61;
v63 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v63))) gea::host::throwGetPropertyOfNullish<void>();
v64 = gea_body_fn_decl_f4_134(b0);
v65 = v62 + v64;
v66 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v66))) gea::host::throwGetPropertyOfNullish<void>();
v67 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_148(b0, (0)), 2147483648LL);
v68 = v65 + v67;
v69 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v69))) gea::host::throwGetPropertyOfNullish<void>();
v70 = gea_body_fn_decl_f4_167(b0, (0));
v71 = v68 + v70;
v72 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v72))) gea::host::throwGetPropertyOfNullish<void>();
v73 = gea_body_fn_decl_f4_186(b0, (0), (0));
v74 = v71 + v73;
v75 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v75))) gea::host::throwGetPropertyOfNullish<void>();
v76 = gea_body_fn_decl_f4_214(b0);
v77 = v74 + v76;
v78 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v78))) gea::host::throwGetPropertyOfNullish<void>();
v79 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_228(b0, (0)), 2147483648LL);
v80 = v77 + v79;
v81 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v81))) gea::host::throwGetPropertyOfNullish<void>();
v82 = gea_body_fn_decl_f4_418_stable_borrow(b0, (0));
v83 = v80 + v82;
v84 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v84))) gea::host::throwGetPropertyOfNullish<void>();
v85 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_472(b0), 1LL);
v86 = v83 + v85;
v87 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v87))) gea::host::throwGetPropertyOfNullish<void>();
v88 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_518(b0), 1LL);
v89 = v86 + v88;
v90 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v90))) gea::host::throwGetPropertyOfNullish<void>();
v91 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_584_stable_borrow(b0), 2147483648LL);
v92 = v89 + v91;
v93 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v93))) gea::host::throwGetPropertyOfNullish<void>();
v94 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_599_stable_borrow(b0, (0)), 2147483648LL);
v95 = v92 + v94;
v96 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v96))) gea::host::throwGetPropertyOfNullish<void>();
v97 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_621_stable_borrow(b0, (0)), 2147483648LL);
v98 = v95 + v97;
v99 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v99))) gea::host::throwGetPropertyOfNullish<void>();
v100 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_643_stable_borrow(b0, (0)), 2147483648LL);
v101 = v98 + v100;
v102 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v102))) gea::host::throwGetPropertyOfNullish<void>();
v103 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_742(b0), 1LL);
v104 = v101 + v103;
v105 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v105))) gea::host::throwGetPropertyOfNullish<void>();
v106 = gea_body_fn_decl_f4_756(b0);
v107 = v104 + v106;
v108 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v108))) gea::host::throwGetPropertyOfNullish<void>();
v109 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_770(b0), 2147483648LL);
v110 = v107 + v109;
v111 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v111))) gea::host::throwGetPropertyOfNullish<void>();
v112 = gea_body_fn_decl_f4_784(b0);
v113 = v110 + v112;
v114 = gea_global_decl_f4_79;
if (!(static_cast<bool>(v114))) gea::host::throwGetPropertyOfNullish<void>();
v115 = gea::requireIntegralCallResult(gea_body_fn_decl_f4_798(b0), 2147483648LL);
b2 = (v113 + v115);
gea::host::console::log(std::string(gea::host::console::inspect(static_cast<double>((b2)))));
}
block3:
return;
}
void gea_body_fn_decl_f1_480(const gea::Ref<gea_class_decl_f1_97>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
return;
}
long long gea_body_fn_decl_f1_499(const gea::Ref<gea_class_decl_f1_97>& gea_this) {
long long v0;
if (!(((gea_this->selectedBank)) == 0LL)) goto block2;
v0 = (gea_this->activeLengthA);
goto block3;
block2:
v0 = (gea_this->activeLengthB);
block3:
return v0;
}
long long gea_body_fn_decl_f1_610(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 16LL);
if (v0) goto block4;
{
long long v1;
if (!(((gea_this->selectedBank)) == 0LL)) goto block8;
v1 = (gea_this->stepModeA->elementIntegerAtIndex((b0)));
goto block9;
block8:
v1 = (gea_this->stepModeB->elementIntegerAtIndex((b0)));
block9:
return v1;
}
}
block4:
return (0);
}
long long gea_body_fn_decl_f1_768(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 16LL);
if (v0) goto block4;
{
long long v1;
if (!(((gea_this->selectedBank)) == 0LL)) goto block8;
v1 = (gea_this->stepTieA->elementIntegerAtIndex((b0)));
goto block9;
block8:
v1 = (gea_this->stepTieB->elementIntegerAtIndex((b0)));
block9:
return v1;
}
}
block4:
return (0);
}
long long gea_body_fn_decl_f1_913(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 16LL);
if (v0) goto block4;
{
long long v1;
if (!(((gea_this->selectedBank)) == 0LL)) goto block8;
v1 = (gea_this->stepStaccatoA->elementIntegerAtIndex((b0)));
goto block9;
block8:
v1 = (gea_this->stepStaccatoB->elementIntegerAtIndex((b0)));
block9:
return v1;
}
}
block4:
return (0);
}
double gea_body_fn_decl_f1_1055(const gea::Ref<gea_class_decl_f1_97>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return (gea_this->depth);
block3:
if (!(((b0)) == 1LL)) goto block6;
return (gea_this->gate);
block6:
if (!(((b0)) == 2LL)) goto block9;
return (gea_this->mix);
block9:
if (!(((b0)) == 3LL)) goto block12;
return (gea_this->swing);
block12:
return (0);
}
void gea_body_fn_decl_f5_145(const gea::Ref<gea_class_decl_f5_97>& gea_this) {

gea_this->count = (0);
gea_this->textLen = (0);
return;
}
void gea_body_fn_decl_f5_164(const gea::Ref<gea_class_decl_f5_97>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, long long gea_arg_9) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_9;
b3 = (gea_this->count);
if (!(((b3)) >= 1024LL)) goto block3;
return;
block3:
{
long long b4;
gea_this->opcodes->setElementIntegerAtIndex((b3), (b0));
gea_this->colors->setElementIntegerAtIndex((b3), (b1));
b4 = ((b3) * (8));
gea_this->params->setElementAtIndex((b4), (gea_arg_2));
gea_this->params->setElementAtIndex(((b4) + (1)), (gea_arg_3));
gea_this->params->setElementAtIndex(((b4) + (2)), (gea_arg_4));
gea_this->params->setElementAtIndex(((b4) + (3)), (gea_arg_5));
gea_this->params->setElementAtIndex(((b4) + (4)), (gea_arg_6));
gea_this->params->setElementAtIndex(((b4) + (5)), (gea_arg_7));
gea_this->params->setElementAtIndex(((b4) + (6)), (gea_arg_8));
gea_this->params->setElementIntegerAtIndex(((b4) + (7)), (b2));
gea_this->count = ((b3) + (1));
return;
}
}
double gea_body_fn_decl_f4_134(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_arg_0->commands->count);
}
double gea_body_fn_decl_f4_148(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

return ((gea_arg_0->commands->opcodes)->elementAt((gea_arg_1)));
}
double gea_body_fn_decl_f4_167(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

return ((gea_arg_0->commands->colors)->elementAt((gea_arg_1)));
}
double gea_body_fn_decl_f4_186(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1, double gea_arg_2) {

return ((gea_arg_0->commands->params)->elementAt(((gea::float64Product((gea_arg_1) * (8))) + (gea_arg_2))));
}
double gea_body_fn_decl_f4_214(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_arg_0->commands->textLen);
}
double gea_body_fn_decl_f4_228(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0, double gea_arg_1) {

return ((gea_arg_0->commands->textArena)->elementAt((gea_arg_1)));
}
double gea_body_fn_decl_f4_472(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_arg_0->state->selectedBank);
}
double gea_body_fn_decl_f4_518(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_arg_0->state->bypass);
}
double gea_body_fn_decl_f4_742(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_arg_0->state->dirty);
}
double gea_body_fn_decl_f4_756(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_arg_0->state->revision);
}
double gea_body_fn_decl_f4_770(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_arg_0->state->lastChangedParam);
}
double gea_body_fn_decl_f4_784(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_arg_0->state->lastChangedValue);
}
double gea_body_fn_decl_f4_798(const gea::Ref<gea_class_decl_f4_43>& gea_arg_0) {

return (gea_arg_0->state->divisionIndex);
}
[[maybe_unused]] void gea_body_region_node_f3_SourceFile_0_module_body() {

gea_global_decl_f3_268 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_268_thunk, nullptr});
gea_global_decl_f3_378 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_378_thunk, nullptr});
gea_global_decl_f3_398 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_398_thunk, nullptr});
gea_global_decl_f3_443 = (gea::CallableObject<bool(double, double, double, double, double, double)>{&gea_body_fn_decl_f3_443_thunk, nullptr});
gea_global_decl_f3_4 = (900);
gea_global_decl_f3_10 = (420);
gea_global_decl_f3_16 = (16);
gea_global_decl_f3_37 = (58);
gea_global_decl_f3_49 = (560);
gea_global_decl_f3_55 = (14);
gea_global_decl_f3_61 = (68);
gea_global_decl_f3_67 = (30);
gea_global_decl_f3_73 = (634);
gea_global_decl_f3_79 = (14);
gea_global_decl_f3_85 = (768);
gea_global_decl_f3_91 = (14);
gea_global_decl_f3_97 = (114);
gea_global_decl_f3_103 = (30);
gea_global_decl_f3_121 = (18);
gea_global_decl_f3_127 = (74);
gea_global_decl_f3_133 = (248);
gea_global_decl_f3_139 = (128);
gea_global_decl_f3_145 = (32);
gea_global_decl_f3_151 = (104);
gea_global_decl_f3_157 = (106);
gea_global_decl_f3_163 = (44);
gea_global_decl_f3_169 = (148);
gea_global_decl_f3_175 = (104);
gea_global_decl_f3_181 = (104);
gea_global_decl_f3_187 = (44);
gea_global_decl_f3_193 = (148);
gea_global_decl_f3_199 = (162);
gea_global_decl_f3_205 = (30);
gea_global_decl_f3_211 = (26);
gea_global_decl_f3_217 = (222);
gea_global_decl_f3_223 = (162);
gea_global_decl_f3_229 = (282);
gea_global_decl_f3_235 = (74);
gea_global_decl_f3_241 = (600);
gea_global_decl_f3_247 = (128);
gea_global_decl_f3_253 = (4);
gea_global_decl_f3_259 = (25);
gea_global_decl_f3_265 = (146);
gea_global_decl_f3_301 = (18);
gea_global_decl_f3_307 = (218);
gea_global_decl_f3_313 = (864);
gea_global_decl_f3_319 = (184);
gea_global_decl_f3_325 = (34);
gea_global_decl_f3_331 = (256);
gea_global_decl_f3_337 = (832);
gea_global_decl_f3_343 = (92);
gea_global_decl_f3_349 = (8);
gea_global_decl_f3_355 = (static_cast<double>(((832) - ((8) * (static_cast<long long>((16)) - (1))))) / static_cast<double>((16)));
gea_global_decl_f3_375 = (74);
gea_global_decl_f3_419 = (static_cast<long long>((8)) + (8));
gea_global_decl_f3_428 = (static_cast<long long>((256)) + (12));
gea_global_decl_f3_437 = (static_cast<long long>((74)) - (24));
return;
}
double gea_body_fn_decl_f3_268(long long gea_arg_0) {
long long b0;
double b1;
b0 = gea_arg_0;
b1 = (static_cast<double>((600)) / static_cast<double>((4)));
return (((282) + (gea::float64Product((b1) * (b0)))) + (gea::float64Product((b1) * (0.5))));
}
double gea_body_fn_decl_f3_378(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
return ((34) + (gea::float64Product((b0) * ((44.5) + (8)))));
}
bool gea_body_fn_decl_f3_443(double gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5) {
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
[[maybe_unused]] void gea_body_region_node_f1_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f1_97>()> v0;
gea_global_decl_f1_10 = (6);
gea_global_decl_f1_16 = (0);
gea_global_decl_f1_22 = (10);
gea_global_decl_f1_28 = (100);
gea_global_decl_f1_34 = (200);
gea_global_decl_f1_40 = (300);
gea_global_decl_f1_46 = (301);
gea_global_decl_f1_52 = (302);
gea_global_decl_f1_58 = (303);
gea_global_decl_f1_64 = (304);
gea_global_decl_f1_70 = (305);
gea_global_decl_f1_76 = (0);
gea_global_decl_f1_82 = (1);
gea_global_decl_f1_88 = (2);
gea_global_decl_f1_94 = (3);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f1_97>()>{&gea_construct_decl_f1_97_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f1_97>()};
gea_global_decl_f1_97 = std::move(v0);
return;
}
[[maybe_unused]] void gea_body_region_node_f5_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f5_97>()> v0;
gea_global_decl_f5_4 = (1);
gea_global_decl_f5_10 = (2);
gea_global_decl_f5_16 = (3);
gea_global_decl_f5_22 = (4);
gea_global_decl_f5_28 = (5);
gea_global_decl_f5_34 = (6);
gea_global_decl_f5_40 = (7);
gea_global_decl_f5_46 = (8);
gea_global_decl_f5_52 = (9);
gea_global_decl_f5_58 = (10);
gea_global_decl_f5_64 = (1024);
gea_global_decl_f5_70 = (8);
gea_global_decl_f5_76 = (4096);
gea_global_decl_f5_82 = (0);
gea_global_decl_f5_88 = (1);
gea_global_decl_f5_94 = (2);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f5_97>()>{&gea_construct_decl_f5_97_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f5_97>()};
gea_global_decl_f5_97 = std::move(v0);
return;
}
long long gea_body_fn_decl_f6_1(long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
b3 = gea_arg_3;
return (((((gea::integerBitwiseAnd((b0), (255))) * (16777216)) + ((gea::integerBitwiseAnd((b1), (255))) * (65536))) + ((gea::integerBitwiseAnd((b2), (255))) * (256))) + (gea::integerBitwiseAnd((b3), (255))));
}
[[maybe_unused]] void gea_body_region_node_f0_SourceFile_0_module_body() {

gea_global_decl_f0_164 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double)>{&gea_body_fn_decl_f0_164_thunk, nullptr});
gea_global_decl_f0_281 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f5_97>, double, double, double, double)>{&gea_body_fn_decl_f0_281_thunk, nullptr});
gea_global_decl_f0_364 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f1_97>, gea::Ref<gea_class_decl_f5_97>)>{&gea_body_fn_decl_f0_364_thunk, nullptr});
gea_global_decl_f0_145 = (3.141592653589793);
gea_global_decl_f0_150 = (gea::float64Product((0.75) * (3.141592653589793)));
gea_global_decl_f0_158 = (gea::float64Product((1.5) * (3.141592653589793)));
return;
}
[[maybe_unused]] void gea_body_region_node_f2_SourceFile_0_module_body() {

gea_global_decl_f2_101 = (gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f2_101_thunk, nullptr});
gea_global_decl_f2_307 = (gea::CallableObject<double(gea::Ref<gea_class_decl_f1_97>, double, double, double)>{&gea_body_fn_decl_f2_307_thunk, nullptr});
gea_global_decl_f2_936 = (gea::CallableObject<double(gea::Ref<gea_class_decl_f1_97>, double, double)>{&gea_body_fn_decl_f2_936_thunk, nullptr});
gea_global_decl_f2_1021 = (gea::CallableObject<double(gea::Ref<gea_class_decl_f1_97>)>{&gea_body_fn_decl_f2_1021_thunk, nullptr});
gea_global_decl_f2_1055 = (gea::CallableObject<double(gea::Ref<gea_class_decl_f1_97>, double, double, double)>{&gea_body_fn_decl_f2_1055_thunk, nullptr});
return;
}
long long gea_body_fn_decl_f1_203(const gea::Ref<gea_class_decl_f1_97>& ) {

return (-(1));
}
long long gea_body_fn_decl_f1_234(const gea::Ref<gea_class_decl_f1_97>& ) {

return (-(1));
}
long long gea_body_fn_decl_f1_100(const gea::Ref<gea_class_decl_f1_97>& ) {

return (124);
}
long long gea_body_fn_decl_f1_105(const gea::Ref<gea_class_decl_f1_97>& ) {

return (3);
}
double gea_body_fn_decl_f1_110(const gea::Ref<gea_class_decl_f1_97>& ) {

return (0.85);
}
double gea_body_fn_decl_f1_115(const gea::Ref<gea_class_decl_f1_97>& ) {

return (0.65);
}
long long gea_body_fn_decl_f1_120(const gea::Ref<gea_class_decl_f1_97>& ) {

return (1);
}
double gea_body_fn_decl_f1_125(const gea::Ref<gea_class_decl_f1_97>& ) {

return (0.14);
}
long long gea_body_fn_decl_f1_130(const gea::Ref<gea_class_decl_f1_97>& ) {

return (0);
}
long long gea_body_fn_decl_f1_135(const gea::Ref<gea_class_decl_f1_97>& ) {

return (0);
}
long long gea_body_fn_decl_f1_140(const gea::Ref<gea_class_decl_f1_97>& ) {

return (2);
}
long long gea_body_fn_decl_f1_145(const gea::Ref<gea_class_decl_f1_97>& ) {

return (12);
}
long long gea_body_fn_decl_f1_150(const gea::Ref<gea_class_decl_f1_97>& ) {

return (16);
}
long long gea_body_fn_decl_f1_209(const gea::Ref<gea_class_decl_f1_97>& ) {

return (0);
}
long long gea_body_fn_decl_f1_214(const gea::Ref<gea_class_decl_f1_97>& ) {

return (0);
}
long long gea_body_fn_decl_f1_219(const gea::Ref<gea_class_decl_f1_97>& ) {

return (0);
}
long long gea_body_fn_decl_f1_224(const gea::Ref<gea_class_decl_f1_97>& ) {

return (1);
}
long long gea_body_fn_decl_f1_229(const gea::Ref<gea_class_decl_f1_97>& ) {

return (1);
}
long long gea_body_fn_decl_f1_240(const gea::Ref<gea_class_decl_f1_97>& ) {

return (0);
}
long long gea_body_fn_decl_f5_100(const gea::Ref<gea_class_decl_f5_97>& ) {

return (0);
}
long long gea_body_fn_decl_f5_105(const gea::Ref<gea_class_decl_f5_97>& ) {

return (0);
}
double gea_body_fn_decl_f4_82() {

return (900);
}
double gea_body_fn_decl_f4_88() {

return (420);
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
gea_body_region_node_f1_SourceFile_0_module_body();
gea_body_region_node_f5_SourceFile_0_module_body();
gea_body_region_node_f6_SourceFile_0_module_body();
gea_body_region_node_f0_SourceFile_0_module_body();
gea_body_region_node_f2_SourceFile_0_module_body();
gea_body_region_node_f4_SourceFile_0_module_body();
gea::detail::drainPromiseJobs();
}
