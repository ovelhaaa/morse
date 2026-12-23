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
struct gea_class_decl_f0_669;
struct gea_class_decl_f11_115;
struct gea_class_decl_f16_55;
struct gea_class_decl_f18_646;
struct gea_class_decl_f20_49;
struct gea_class_decl_f2_1577;
struct gea_class_decl_f3_1320;
struct gea_class_decl_f7_175;
struct gea_record_type_553;
}  // namespace
namespace gea::detail {
template <> inline constexpr bool dynamicProtocolOmitted<gea::ArrayObject<gea::Ref<gea_class_decl_f11_115>>> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea::ArrayObject<gea::Ref<gea_class_decl_f3_1320>>> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f0_669> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f11_115> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f16_55> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f18_646> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f20_49> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f2_1577> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f3_1320> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_class_decl_f7_175> = true;
template <> inline constexpr bool dynamicProtocolOmitted<gea_record_type_553> = true;
}  // namespace gea::detail
namespace {
struct gea_class_decl_f0_669;
struct gea_class_decl_f11_115;
struct gea_class_decl_f16_55;
struct gea_class_decl_f18_646;
struct gea_class_decl_f20_49;
struct gea_class_decl_f2_1577;
struct gea_class_decl_f3_1320;
struct gea_class_decl_f7_175;
struct gea_record_type_553;
struct gea_class_decl_f0_669 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f0_669& value, gea::detail::RefVisitor& visitor)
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
struct gea_class_decl_f11_115 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  double capacity;
  double count;
  double overflowCount;
  double textOverflowCount;
  double polyOverflowCount;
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
  gea::Ref<gea::TypedArray<double>> polyX;
  gea::Ref<gea::TypedArray<double>> polyY;
  double polyUsed;
  static inline bool gea_present_capacity = true;
  static inline bool gea_present_count = true;
  static inline bool gea_present_overflowCount = true;
  static inline bool gea_present_textOverflowCount = true;
  static inline bool gea_present_polyOverflowCount = true;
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
  static inline bool gea_present_polyX = true;
  static inline bool gea_present_polyY = true;
  static inline bool gea_present_polyUsed = true;
  static inline gea::NativeIndexAttributes gea_attributes_capacity;
  static inline gea::NativeIndexAttributes gea_attributes_count;
  static inline gea::NativeIndexAttributes gea_attributes_overflowCount;
  static inline gea::NativeIndexAttributes gea_attributes_textOverflowCount;
  static inline gea::NativeIndexAttributes gea_attributes_polyOverflowCount;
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
  static inline gea::NativeIndexAttributes gea_attributes_polyX;
  static inline gea::NativeIndexAttributes gea_attributes_polyY;
  static inline gea::NativeIndexAttributes gea_attributes_polyUsed;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f11_115& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(capacity)>::supported || gea::detail::TraceEdges<decltype(count)>::supported || gea::detail::TraceEdges<decltype(overflowCount)>::supported || gea::detail::TraceEdges<decltype(textOverflowCount)>::supported || gea::detail::TraceEdges<decltype(polyOverflowCount)>::supported || gea::detail::TraceEdges<decltype(opcodes)>::supported || gea::detail::TraceEdges<decltype(x)>::supported || gea::detail::TraceEdges<decltype(y)>::supported || gea::detail::TraceEdges<decltype(w)>::supported || gea::detail::TraceEdges<decltype(h)>::supported || gea::detail::TraceEdges<decltype(p0)>::supported || gea::detail::TraceEdges<decltype(p1)>::supported || gea::detail::TraceEdges<decltype(p2)>::supported || gea::detail::TraceEdges<decltype(color)>::supported || gea::detail::TraceEdges<decltype(color2)>::supported || gea::detail::TraceEdges<decltype(textOffset)>::supported || gea::detail::TraceEdges<decltype(textLength)>::supported || gea::detail::TraceEdges<decltype(textArena)>::supported || gea::detail::TraceEdges<decltype(textArenaUsed)>::supported || gea::detail::TraceEdges<decltype(polyX)>::supported || gea::detail::TraceEdges<decltype(polyY)>::supported || gea::detail::TraceEdges<decltype(polyUsed)>::supported> {
    gea::detail::traceRefs(value.capacity, visitor);
    gea::detail::traceRefs(value.count, visitor);
    gea::detail::traceRefs(value.overflowCount, visitor);
    gea::detail::traceRefs(value.textOverflowCount, visitor);
    gea::detail::traceRefs(value.polyOverflowCount, visitor);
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
    gea::detail::traceRefs(value.polyX, visitor);
    gea::detail::traceRefs(value.polyY, visitor);
    gea::detail::traceRefs(value.polyUsed, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_class_decl_f11_115> gea_stringFieldMetadata[] = {
    {"capacity", &gea_class_decl_f11_115::gea_present_capacity, &gea_class_decl_f11_115::gea_attributes_capacity},
    {"count", &gea_class_decl_f11_115::gea_present_count, &gea_class_decl_f11_115::gea_attributes_count},
    {"overflowCount", &gea_class_decl_f11_115::gea_present_overflowCount, &gea_class_decl_f11_115::gea_attributes_overflowCount},
    {"textOverflowCount", &gea_class_decl_f11_115::gea_present_textOverflowCount, &gea_class_decl_f11_115::gea_attributes_textOverflowCount},
    {"polyOverflowCount", &gea_class_decl_f11_115::gea_present_polyOverflowCount, &gea_class_decl_f11_115::gea_attributes_polyOverflowCount},
    {"opcodes", &gea_class_decl_f11_115::gea_present_opcodes, &gea_class_decl_f11_115::gea_attributes_opcodes},
    {"x", &gea_class_decl_f11_115::gea_present_x, &gea_class_decl_f11_115::gea_attributes_x},
    {"y", &gea_class_decl_f11_115::gea_present_y, &gea_class_decl_f11_115::gea_attributes_y},
    {"w", &gea_class_decl_f11_115::gea_present_w, &gea_class_decl_f11_115::gea_attributes_w},
    {"h", &gea_class_decl_f11_115::gea_present_h, &gea_class_decl_f11_115::gea_attributes_h},
    {"p0", &gea_class_decl_f11_115::gea_present_p0, &gea_class_decl_f11_115::gea_attributes_p0},
    {"p1", &gea_class_decl_f11_115::gea_present_p1, &gea_class_decl_f11_115::gea_attributes_p1},
    {"p2", &gea_class_decl_f11_115::gea_present_p2, &gea_class_decl_f11_115::gea_attributes_p2},
    {"color", &gea_class_decl_f11_115::gea_present_color, &gea_class_decl_f11_115::gea_attributes_color},
    {"color2", &gea_class_decl_f11_115::gea_present_color2, &gea_class_decl_f11_115::gea_attributes_color2},
    {"textOffset", &gea_class_decl_f11_115::gea_present_textOffset, &gea_class_decl_f11_115::gea_attributes_textOffset},
    {"textLength", &gea_class_decl_f11_115::gea_present_textLength, &gea_class_decl_f11_115::gea_attributes_textLength},
    {"textArena", &gea_class_decl_f11_115::gea_present_textArena, &gea_class_decl_f11_115::gea_attributes_textArena},
    {"textArenaUsed", &gea_class_decl_f11_115::gea_present_textArenaUsed, &gea_class_decl_f11_115::gea_attributes_textArenaUsed},
    {"polyX", &gea_class_decl_f11_115::gea_present_polyX, &gea_class_decl_f11_115::gea_attributes_polyX},
    {"polyY", &gea_class_decl_f11_115::gea_present_polyY, &gea_class_decl_f11_115::gea_attributes_polyY},
    {"polyUsed", &gea_class_decl_f11_115::gea_present_polyUsed, &gea_class_decl_f11_115::gea_attributes_polyUsed},
  };
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("capacity", self.gea_present_capacity, self.gea_attributes_capacity)
      || visit("count", self.gea_present_count, self.gea_attributes_count)
      || visit("overflowCount", self.gea_present_overflowCount, self.gea_attributes_overflowCount)
      || visit("textOverflowCount", self.gea_present_textOverflowCount, self.gea_attributes_textOverflowCount)
      || visit("polyOverflowCount", self.gea_present_polyOverflowCount, self.gea_attributes_polyOverflowCount)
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
      || visit("textArenaUsed", self.gea_present_textArenaUsed, self.gea_attributes_textArenaUsed)
      || visit("polyX", self.gea_present_polyX, self.gea_attributes_polyX)
      || visit("polyY", self.gea_present_polyY, self.gea_attributes_polyY)
      || visit("polyUsed", self.gea_present_polyUsed, self.gea_attributes_polyUsed);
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
struct gea_class_decl_f16_55 final {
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
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f16_55& value, gea::detail::RefVisitor& visitor)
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
struct gea_class_decl_f18_646 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  gea::Ref<gea::TypedArray<int32_t>> modScratch;
  static inline bool gea_present_modScratch = true;
  static inline gea::NativeIndexAttributes gea_attributes_modScratch;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f18_646& value, gea::detail::RefVisitor& visitor)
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
struct gea_class_decl_f20_49 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f3_1320>>> states;
  gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f11_115>>> buffers;
  gea::Ref<gea_class_decl_f18_646> controller{gea::Ref<gea_class_decl_f18_646>::undefined()};
  gea::Ref<gea_class_decl_f0_669> renderer{gea::Ref<gea_class_decl_f0_669>::undefined()};
  static inline bool gea_present_states = true;
  static inline bool gea_present_buffers = true;
  static inline bool gea_present_controller = true;
  static inline bool gea_present_renderer = true;
  static inline gea::NativeIndexAttributes gea_attributes_states;
  static inline gea::NativeIndexAttributes gea_attributes_buffers;
  static inline gea::NativeIndexAttributes gea_attributes_controller;
  static inline gea::NativeIndexAttributes gea_attributes_renderer;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f20_49& value, gea::detail::RefVisitor& visitor)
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
struct gea_class_decl_f2_1577 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  gea::Ref<gea::TypedArray<double>> curveL;
  gea::Ref<gea::TypedArray<double>> curveR;
  gea::Ref<gea::TypedArray<double>> stepGridFractions;
  gea::Ref<gea::TypedArray<double>> stepDurs;
  gea::Ref<gea::TypedArray<double>> stepStarts;
  double cachedRevision;
  long long computeCount;
  static inline bool gea_present_curveL = true;
  static inline bool gea_present_curveR = true;
  static inline bool gea_present_stepGridFractions = true;
  static inline bool gea_present_stepDurs = true;
  static inline bool gea_present_stepStarts = true;
  static inline bool gea_present_cachedRevision = true;
  static inline bool gea_present_computeCount = true;
  static inline gea::NativeIndexAttributes gea_attributes_curveL;
  static inline gea::NativeIndexAttributes gea_attributes_curveR;
  static inline gea::NativeIndexAttributes gea_attributes_stepGridFractions;
  static inline gea::NativeIndexAttributes gea_attributes_stepDurs;
  static inline gea::NativeIndexAttributes gea_attributes_stepStarts;
  static inline gea::NativeIndexAttributes gea_attributes_cachedRevision;
  static inline gea::NativeIndexAttributes gea_attributes_computeCount;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f2_1577& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(curveL)>::supported || gea::detail::TraceEdges<decltype(curveR)>::supported || gea::detail::TraceEdges<decltype(stepGridFractions)>::supported || gea::detail::TraceEdges<decltype(stepDurs)>::supported || gea::detail::TraceEdges<decltype(stepStarts)>::supported || gea::detail::TraceEdges<decltype(cachedRevision)>::supported || gea::detail::TraceEdges<decltype(computeCount)>::supported> {
    gea::detail::traceRefs(value.curveL, visitor);
    gea::detail::traceRefs(value.curveR, visitor);
    gea::detail::traceRefs(value.stepGridFractions, visitor);
    gea::detail::traceRefs(value.stepDurs, visitor);
    gea::detail::traceRefs(value.stepStarts, visitor);
    gea::detail::traceRefs(value.cachedRevision, visitor);
    gea::detail::traceRefs(value.computeCount, visitor);
    return {};
  }
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("curveL", self.gea_present_curveL, self.gea_attributes_curveL)
      || visit("curveR", self.gea_present_curveR, self.gea_attributes_curveR)
      || visit("stepGridFractions", self.gea_present_stepGridFractions, self.gea_attributes_stepGridFractions)
      || visit("stepDurs", self.gea_present_stepDurs, self.gea_attributes_stepDurs)
      || visit("stepStarts", self.gea_present_stepStarts, self.gea_attributes_stepStarts)
      || visit("cachedRevision", self.gea_present_cachedRevision, self.gea_attributes_cachedRevision)
      || visit("computeCount", self.gea_present_computeCount, self.gea_attributes_computeCount);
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
    if (gea_present_curveL) gea_declared.push_back(gea::PropertyKey::string("curveL"));
    if (gea_present_curveR) gea_declared.push_back(gea::PropertyKey::string("curveR"));
    if (gea_present_stepGridFractions) gea_declared.push_back(gea::PropertyKey::string("stepGridFractions"));
    if (gea_present_stepDurs) gea_declared.push_back(gea::PropertyKey::string("stepDurs"));
    if (gea_present_stepStarts) gea_declared.push_back(gea::PropertyKey::string("stepStarts"));
    if (gea_present_cachedRevision) gea_declared.push_back(gea::PropertyKey::string("cachedRevision"));
    if (gea_present_computeCount) gea_declared.push_back(gea::PropertyKey::string("computeCount"));
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
  }
  bool gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    if (gea_present_curveL && gea_attributes_curveL.enumerable) gea_out.push_back("curveL");
    if (gea_present_curveR && gea_attributes_curveR.enumerable) gea_out.push_back("curveR");
    if (gea_present_stepGridFractions && gea_attributes_stepGridFractions.enumerable) gea_out.push_back("stepGridFractions");
    if (gea_present_stepDurs && gea_attributes_stepDurs.enumerable) gea_out.push_back("stepDurs");
    if (gea_present_stepStarts && gea_attributes_stepStarts.enumerable) gea_out.push_back("stepStarts");
    if (gea_present_cachedRevision && gea_attributes_cachedRevision.enumerable) gea_out.push_back("cachedRevision");
    if (gea_present_computeCount && gea_attributes_computeCount.enumerable) gea_out.push_back("computeCount");
    return true;
  }
};
struct gea_class_decl_f3_1320 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  double depth;
  double gate;
  double mix;
  double swing;
  double attackNorm;
  double releaseNorm;
  double outputNorm;
  double internalBpm;
  double effectiveBpm;
  double syncEnabled;
  double divisionIndex;
  double activeLength;
  double shapeId;
  double stereoMode;
  double stereoOffset;
  double selectedBank;
  double chainMode;
  double quantize;
  double bypass;
  double presetIndex;
  double presetModified;
  double gridPage;
  double editingChannel;
  double openOverlay;
  double popoverStepIndex;
  double popoverDragControl;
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
  double uiTimeMs;
  gea::Ref<gea::TypedArray<double>> tapTimesMs;
  double tapCount;
  double tapLastMs;
  double randomSeed;
  gea::Ref<gea::TypedArray<uint8_t>> undoEnabled;
  gea::Ref<gea::TypedArray<uint8_t>> undoTie;
  gea::Ref<gea::TypedArray<uint8_t>> undoRatchet;
  gea::Ref<gea::TypedArray<double>> undoLevel;
  gea::Ref<gea::TypedArray<double>> undoGate;
  double undoCursor;
  double undoDepth;
  double redoDepth;
  double activeDragKnob;
  double dragStartY;
  double dragLastY;
  double dragStartValue;
  double dragCurrentValue;
  double dragFineActive;
  double stepDragMode;
  double stepDragStartStep;
  double stepDragStartX;
  double stepDragStartY;
  double stepDragStartLevel;
  double stepDragPaintTarget;
  double stepDragUndoPushed;
  gea::Ref<gea::TypedArray<uint8_t>> stepDragPaintedMask;
  double hoverTarget;
  double pressedTarget;
  gea::Ref<gea_class_decl_f2_1577> envelopeCache{gea::Ref<gea_class_decl_f2_1577>::undefined()};
  double envelopeRevision;
  gea::Ref<gea_class_decl_f16_55> events{gea::Ref<gea_class_decl_f16_55>::undefined()};
  gea::Ref<gea_class_decl_f7_175> dirtyRegion{gea::Ref<gea_class_decl_f7_175>::undefined()};
  double dirty;
  double revision;
  static inline bool gea_present_depth = true;
  static inline bool gea_present_gate = true;
  static inline bool gea_present_mix = true;
  static inline bool gea_present_swing = true;
  static inline bool gea_present_attackNorm = true;
  static inline bool gea_present_releaseNorm = true;
  static inline bool gea_present_outputNorm = true;
  static inline bool gea_present_internalBpm = true;
  static inline bool gea_present_effectiveBpm = true;
  static inline bool gea_present_syncEnabled = true;
  static inline bool gea_present_divisionIndex = true;
  static inline bool gea_present_activeLength = true;
  static inline bool gea_present_shapeId = true;
  static inline bool gea_present_stereoMode = true;
  static inline bool gea_present_stereoOffset = true;
  static inline bool gea_present_selectedBank = true;
  static inline bool gea_present_chainMode = true;
  static inline bool gea_present_quantize = true;
  static inline bool gea_present_bypass = true;
  static inline bool gea_present_presetIndex = true;
  static inline bool gea_present_presetModified = true;
  static inline bool gea_present_gridPage = true;
  static inline bool gea_present_editingChannel = true;
  static inline bool gea_present_openOverlay = true;
  static inline bool gea_present_popoverStepIndex = true;
  static inline bool gea_present_popoverDragControl = true;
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
  static inline bool gea_present_uiTimeMs = true;
  static inline bool gea_present_tapTimesMs = true;
  static inline bool gea_present_tapCount = true;
  static inline bool gea_present_tapLastMs = true;
  static inline bool gea_present_randomSeed = true;
  static inline bool gea_present_undoEnabled = true;
  static inline bool gea_present_undoTie = true;
  static inline bool gea_present_undoRatchet = true;
  static inline bool gea_present_undoLevel = true;
  static inline bool gea_present_undoGate = true;
  static inline bool gea_present_undoCursor = true;
  static inline bool gea_present_undoDepth = true;
  static inline bool gea_present_redoDepth = true;
  static inline bool gea_present_activeDragKnob = true;
  static inline bool gea_present_dragStartY = true;
  static inline bool gea_present_dragLastY = true;
  static inline bool gea_present_dragStartValue = true;
  static inline bool gea_present_dragCurrentValue = true;
  static inline bool gea_present_dragFineActive = true;
  static inline bool gea_present_stepDragMode = true;
  static inline bool gea_present_stepDragStartStep = true;
  static inline bool gea_present_stepDragStartX = true;
  static inline bool gea_present_stepDragStartY = true;
  static inline bool gea_present_stepDragStartLevel = true;
  static inline bool gea_present_stepDragPaintTarget = true;
  static inline bool gea_present_stepDragUndoPushed = true;
  static inline bool gea_present_stepDragPaintedMask = true;
  static inline bool gea_present_hoverTarget = true;
  static inline bool gea_present_pressedTarget = true;
  static inline bool gea_present_envelopeCache = true;
  static inline bool gea_present_envelopeRevision = true;
  static inline bool gea_present_events = true;
  static inline bool gea_present_dirtyRegion = true;
  static inline bool gea_present_dirty = true;
  static inline bool gea_present_revision = true;
  static inline gea::NativeIndexAttributes gea_attributes_depth;
  static inline gea::NativeIndexAttributes gea_attributes_gate;
  static inline gea::NativeIndexAttributes gea_attributes_mix;
  static inline gea::NativeIndexAttributes gea_attributes_swing;
  static inline gea::NativeIndexAttributes gea_attributes_attackNorm;
  static inline gea::NativeIndexAttributes gea_attributes_releaseNorm;
  static inline gea::NativeIndexAttributes gea_attributes_outputNorm;
  static inline gea::NativeIndexAttributes gea_attributes_internalBpm;
  static inline gea::NativeIndexAttributes gea_attributes_effectiveBpm;
  static inline gea::NativeIndexAttributes gea_attributes_syncEnabled;
  static inline gea::NativeIndexAttributes gea_attributes_divisionIndex;
  static inline gea::NativeIndexAttributes gea_attributes_activeLength;
  static inline gea::NativeIndexAttributes gea_attributes_shapeId;
  static inline gea::NativeIndexAttributes gea_attributes_stereoMode;
  static inline gea::NativeIndexAttributes gea_attributes_stereoOffset;
  static inline gea::NativeIndexAttributes gea_attributes_selectedBank;
  static inline gea::NativeIndexAttributes gea_attributes_chainMode;
  static inline gea::NativeIndexAttributes gea_attributes_quantize;
  static inline gea::NativeIndexAttributes gea_attributes_bypass;
  static inline gea::NativeIndexAttributes gea_attributes_presetIndex;
  static inline gea::NativeIndexAttributes gea_attributes_presetModified;
  static inline gea::NativeIndexAttributes gea_attributes_gridPage;
  static inline gea::NativeIndexAttributes gea_attributes_editingChannel;
  static inline gea::NativeIndexAttributes gea_attributes_openOverlay;
  static inline gea::NativeIndexAttributes gea_attributes_popoverStepIndex;
  static inline gea::NativeIndexAttributes gea_attributes_popoverDragControl;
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
  static inline gea::NativeIndexAttributes gea_attributes_uiTimeMs;
  static inline gea::NativeIndexAttributes gea_attributes_tapTimesMs;
  static inline gea::NativeIndexAttributes gea_attributes_tapCount;
  static inline gea::NativeIndexAttributes gea_attributes_tapLastMs;
  static inline gea::NativeIndexAttributes gea_attributes_randomSeed;
  static inline gea::NativeIndexAttributes gea_attributes_undoEnabled;
  static inline gea::NativeIndexAttributes gea_attributes_undoTie;
  static inline gea::NativeIndexAttributes gea_attributes_undoRatchet;
  static inline gea::NativeIndexAttributes gea_attributes_undoLevel;
  static inline gea::NativeIndexAttributes gea_attributes_undoGate;
  static inline gea::NativeIndexAttributes gea_attributes_undoCursor;
  static inline gea::NativeIndexAttributes gea_attributes_undoDepth;
  static inline gea::NativeIndexAttributes gea_attributes_redoDepth;
  static inline gea::NativeIndexAttributes gea_attributes_activeDragKnob;
  static inline gea::NativeIndexAttributes gea_attributes_dragStartY;
  static inline gea::NativeIndexAttributes gea_attributes_dragLastY;
  static inline gea::NativeIndexAttributes gea_attributes_dragStartValue;
  static inline gea::NativeIndexAttributes gea_attributes_dragCurrentValue;
  static inline gea::NativeIndexAttributes gea_attributes_dragFineActive;
  static inline gea::NativeIndexAttributes gea_attributes_stepDragMode;
  static inline gea::NativeIndexAttributes gea_attributes_stepDragStartStep;
  static inline gea::NativeIndexAttributes gea_attributes_stepDragStartX;
  static inline gea::NativeIndexAttributes gea_attributes_stepDragStartY;
  static inline gea::NativeIndexAttributes gea_attributes_stepDragStartLevel;
  static inline gea::NativeIndexAttributes gea_attributes_stepDragPaintTarget;
  static inline gea::NativeIndexAttributes gea_attributes_stepDragUndoPushed;
  static inline gea::NativeIndexAttributes gea_attributes_stepDragPaintedMask;
  static inline gea::NativeIndexAttributes gea_attributes_hoverTarget;
  static inline gea::NativeIndexAttributes gea_attributes_pressedTarget;
  static inline gea::NativeIndexAttributes gea_attributes_envelopeCache;
  static inline gea::NativeIndexAttributes gea_attributes_envelopeRevision;
  static inline gea::NativeIndexAttributes gea_attributes_events;
  static inline gea::NativeIndexAttributes gea_attributes_dirtyRegion;
  static inline gea::NativeIndexAttributes gea_attributes_dirty;
  static inline gea::NativeIndexAttributes gea_attributes_revision;
  static constexpr bool gea_traceLeaf = true;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f3_1320& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(depth)>::supported || gea::detail::TraceEdges<decltype(gate)>::supported || gea::detail::TraceEdges<decltype(mix)>::supported || gea::detail::TraceEdges<decltype(swing)>::supported || gea::detail::TraceEdges<decltype(attackNorm)>::supported || gea::detail::TraceEdges<decltype(releaseNorm)>::supported || gea::detail::TraceEdges<decltype(outputNorm)>::supported || gea::detail::TraceEdges<decltype(internalBpm)>::supported || gea::detail::TraceEdges<decltype(effectiveBpm)>::supported || gea::detail::TraceEdges<decltype(syncEnabled)>::supported || gea::detail::TraceEdges<decltype(divisionIndex)>::supported || gea::detail::TraceEdges<decltype(activeLength)>::supported || gea::detail::TraceEdges<decltype(shapeId)>::supported || gea::detail::TraceEdges<decltype(stereoMode)>::supported || gea::detail::TraceEdges<decltype(stereoOffset)>::supported || gea::detail::TraceEdges<decltype(selectedBank)>::supported || gea::detail::TraceEdges<decltype(chainMode)>::supported || gea::detail::TraceEdges<decltype(quantize)>::supported || gea::detail::TraceEdges<decltype(bypass)>::supported || gea::detail::TraceEdges<decltype(presetIndex)>::supported || gea::detail::TraceEdges<decltype(presetModified)>::supported || gea::detail::TraceEdges<decltype(gridPage)>::supported || gea::detail::TraceEdges<decltype(editingChannel)>::supported || gea::detail::TraceEdges<decltype(openOverlay)>::supported || gea::detail::TraceEdges<decltype(popoverStepIndex)>::supported || gea::detail::TraceEdges<decltype(popoverDragControl)>::supported || gea::detail::TraceEdges<decltype(playheadStep)>::supported || gea::detail::TraceEdges<decltype(stepPhase)>::supported || gea::detail::TraceEdges<decltype(cycleProgress)>::supported || gea::detail::TraceEdges<decltype(playingBank)>::supported || gea::detail::TraceEdges<decltype(pendingBank)>::supported || gea::detail::TraceEdges<decltype(hostSyncActive)>::supported || gea::detail::TraceEdges<decltype(isPlaying)>::supported || gea::detail::TraceEdges<decltype(envL)>::supported || gea::detail::TraceEdges<decltype(envR)>::supported || gea::detail::TraceEdges<decltype(stepEnabled)>::supported || gea::detail::TraceEdges<decltype(stepTie)>::supported || gea::detail::TraceEdges<decltype(stepRatchet)>::supported || gea::detail::TraceEdges<decltype(stepLevel)>::supported || gea::detail::TraceEdges<decltype(stepGateOverride)>::supported || gea::detail::TraceEdges<decltype(uiTimeMs)>::supported || gea::detail::TraceEdges<decltype(tapTimesMs)>::supported || gea::detail::TraceEdges<decltype(tapCount)>::supported || gea::detail::TraceEdges<decltype(tapLastMs)>::supported || gea::detail::TraceEdges<decltype(randomSeed)>::supported || gea::detail::TraceEdges<decltype(undoEnabled)>::supported || gea::detail::TraceEdges<decltype(undoTie)>::supported || gea::detail::TraceEdges<decltype(undoRatchet)>::supported || gea::detail::TraceEdges<decltype(undoLevel)>::supported || gea::detail::TraceEdges<decltype(undoGate)>::supported || gea::detail::TraceEdges<decltype(undoCursor)>::supported || gea::detail::TraceEdges<decltype(undoDepth)>::supported || gea::detail::TraceEdges<decltype(redoDepth)>::supported || gea::detail::TraceEdges<decltype(activeDragKnob)>::supported || gea::detail::TraceEdges<decltype(dragStartY)>::supported || gea::detail::TraceEdges<decltype(dragLastY)>::supported || gea::detail::TraceEdges<decltype(dragStartValue)>::supported || gea::detail::TraceEdges<decltype(dragCurrentValue)>::supported || gea::detail::TraceEdges<decltype(dragFineActive)>::supported || gea::detail::TraceEdges<decltype(stepDragMode)>::supported || gea::detail::TraceEdges<decltype(stepDragStartStep)>::supported || gea::detail::TraceEdges<decltype(stepDragStartX)>::supported || gea::detail::TraceEdges<decltype(stepDragStartY)>::supported || gea::detail::TraceEdges<decltype(stepDragStartLevel)>::supported || gea::detail::TraceEdges<decltype(stepDragPaintTarget)>::supported || gea::detail::TraceEdges<decltype(stepDragUndoPushed)>::supported || gea::detail::TraceEdges<decltype(stepDragPaintedMask)>::supported || gea::detail::TraceEdges<decltype(hoverTarget)>::supported || gea::detail::TraceEdges<decltype(pressedTarget)>::supported || gea::detail::TraceEdges<decltype(envelopeCache)>::supported || gea::detail::TraceEdges<decltype(envelopeRevision)>::supported || gea::detail::TraceEdges<decltype(events)>::supported || gea::detail::TraceEdges<decltype(dirtyRegion)>::supported || gea::detail::TraceEdges<decltype(dirty)>::supported || gea::detail::TraceEdges<decltype(revision)>::supported> {
    gea::detail::traceRefs(value.depth, visitor);
    gea::detail::traceRefs(value.gate, visitor);
    gea::detail::traceRefs(value.mix, visitor);
    gea::detail::traceRefs(value.swing, visitor);
    gea::detail::traceRefs(value.attackNorm, visitor);
    gea::detail::traceRefs(value.releaseNorm, visitor);
    gea::detail::traceRefs(value.outputNorm, visitor);
    gea::detail::traceRefs(value.internalBpm, visitor);
    gea::detail::traceRefs(value.effectiveBpm, visitor);
    gea::detail::traceRefs(value.syncEnabled, visitor);
    gea::detail::traceRefs(value.divisionIndex, visitor);
    gea::detail::traceRefs(value.activeLength, visitor);
    gea::detail::traceRefs(value.shapeId, visitor);
    gea::detail::traceRefs(value.stereoMode, visitor);
    gea::detail::traceRefs(value.stereoOffset, visitor);
    gea::detail::traceRefs(value.selectedBank, visitor);
    gea::detail::traceRefs(value.chainMode, visitor);
    gea::detail::traceRefs(value.quantize, visitor);
    gea::detail::traceRefs(value.bypass, visitor);
    gea::detail::traceRefs(value.presetIndex, visitor);
    gea::detail::traceRefs(value.presetModified, visitor);
    gea::detail::traceRefs(value.gridPage, visitor);
    gea::detail::traceRefs(value.editingChannel, visitor);
    gea::detail::traceRefs(value.openOverlay, visitor);
    gea::detail::traceRefs(value.popoverStepIndex, visitor);
    gea::detail::traceRefs(value.popoverDragControl, visitor);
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
    gea::detail::traceRefs(value.uiTimeMs, visitor);
    gea::detail::traceRefs(value.tapTimesMs, visitor);
    gea::detail::traceRefs(value.tapCount, visitor);
    gea::detail::traceRefs(value.tapLastMs, visitor);
    gea::detail::traceRefs(value.randomSeed, visitor);
    gea::detail::traceRefs(value.undoEnabled, visitor);
    gea::detail::traceRefs(value.undoTie, visitor);
    gea::detail::traceRefs(value.undoRatchet, visitor);
    gea::detail::traceRefs(value.undoLevel, visitor);
    gea::detail::traceRefs(value.undoGate, visitor);
    gea::detail::traceRefs(value.undoCursor, visitor);
    gea::detail::traceRefs(value.undoDepth, visitor);
    gea::detail::traceRefs(value.redoDepth, visitor);
    gea::detail::traceRefs(value.activeDragKnob, visitor);
    gea::detail::traceRefs(value.dragStartY, visitor);
    gea::detail::traceRefs(value.dragLastY, visitor);
    gea::detail::traceRefs(value.dragStartValue, visitor);
    gea::detail::traceRefs(value.dragCurrentValue, visitor);
    gea::detail::traceRefs(value.dragFineActive, visitor);
    gea::detail::traceRefs(value.stepDragMode, visitor);
    gea::detail::traceRefs(value.stepDragStartStep, visitor);
    gea::detail::traceRefs(value.stepDragStartX, visitor);
    gea::detail::traceRefs(value.stepDragStartY, visitor);
    gea::detail::traceRefs(value.stepDragStartLevel, visitor);
    gea::detail::traceRefs(value.stepDragPaintTarget, visitor);
    gea::detail::traceRefs(value.stepDragUndoPushed, visitor);
    gea::detail::traceRefs(value.stepDragPaintedMask, visitor);
    gea::detail::traceRefs(value.hoverTarget, visitor);
    gea::detail::traceRefs(value.pressedTarget, visitor);
    gea::detail::traceRefs(value.envelopeCache, visitor);
    gea::detail::traceRefs(value.envelopeRevision, visitor);
    gea::detail::traceRefs(value.events, visitor);
    gea::detail::traceRefs(value.dirtyRegion, visitor);
    gea::detail::traceRefs(value.dirty, visitor);
    gea::detail::traceRefs(value.revision, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_class_decl_f3_1320> gea_stringFieldMetadata[] = {
    {"depth", &gea_class_decl_f3_1320::gea_present_depth, &gea_class_decl_f3_1320::gea_attributes_depth},
    {"gate", &gea_class_decl_f3_1320::gea_present_gate, &gea_class_decl_f3_1320::gea_attributes_gate},
    {"mix", &gea_class_decl_f3_1320::gea_present_mix, &gea_class_decl_f3_1320::gea_attributes_mix},
    {"swing", &gea_class_decl_f3_1320::gea_present_swing, &gea_class_decl_f3_1320::gea_attributes_swing},
    {"attackNorm", &gea_class_decl_f3_1320::gea_present_attackNorm, &gea_class_decl_f3_1320::gea_attributes_attackNorm},
    {"releaseNorm", &gea_class_decl_f3_1320::gea_present_releaseNorm, &gea_class_decl_f3_1320::gea_attributes_releaseNorm},
    {"outputNorm", &gea_class_decl_f3_1320::gea_present_outputNorm, &gea_class_decl_f3_1320::gea_attributes_outputNorm},
    {"internalBpm", &gea_class_decl_f3_1320::gea_present_internalBpm, &gea_class_decl_f3_1320::gea_attributes_internalBpm},
    {"effectiveBpm", &gea_class_decl_f3_1320::gea_present_effectiveBpm, &gea_class_decl_f3_1320::gea_attributes_effectiveBpm},
    {"syncEnabled", &gea_class_decl_f3_1320::gea_present_syncEnabled, &gea_class_decl_f3_1320::gea_attributes_syncEnabled},
    {"divisionIndex", &gea_class_decl_f3_1320::gea_present_divisionIndex, &gea_class_decl_f3_1320::gea_attributes_divisionIndex},
    {"activeLength", &gea_class_decl_f3_1320::gea_present_activeLength, &gea_class_decl_f3_1320::gea_attributes_activeLength},
    {"shapeId", &gea_class_decl_f3_1320::gea_present_shapeId, &gea_class_decl_f3_1320::gea_attributes_shapeId},
    {"stereoMode", &gea_class_decl_f3_1320::gea_present_stereoMode, &gea_class_decl_f3_1320::gea_attributes_stereoMode},
    {"stereoOffset", &gea_class_decl_f3_1320::gea_present_stereoOffset, &gea_class_decl_f3_1320::gea_attributes_stereoOffset},
    {"selectedBank", &gea_class_decl_f3_1320::gea_present_selectedBank, &gea_class_decl_f3_1320::gea_attributes_selectedBank},
    {"chainMode", &gea_class_decl_f3_1320::gea_present_chainMode, &gea_class_decl_f3_1320::gea_attributes_chainMode},
    {"quantize", &gea_class_decl_f3_1320::gea_present_quantize, &gea_class_decl_f3_1320::gea_attributes_quantize},
    {"bypass", &gea_class_decl_f3_1320::gea_present_bypass, &gea_class_decl_f3_1320::gea_attributes_bypass},
    {"presetIndex", &gea_class_decl_f3_1320::gea_present_presetIndex, &gea_class_decl_f3_1320::gea_attributes_presetIndex},
    {"presetModified", &gea_class_decl_f3_1320::gea_present_presetModified, &gea_class_decl_f3_1320::gea_attributes_presetModified},
    {"gridPage", &gea_class_decl_f3_1320::gea_present_gridPage, &gea_class_decl_f3_1320::gea_attributes_gridPage},
    {"editingChannel", &gea_class_decl_f3_1320::gea_present_editingChannel, &gea_class_decl_f3_1320::gea_attributes_editingChannel},
    {"openOverlay", &gea_class_decl_f3_1320::gea_present_openOverlay, &gea_class_decl_f3_1320::gea_attributes_openOverlay},
    {"popoverStepIndex", &gea_class_decl_f3_1320::gea_present_popoverStepIndex, &gea_class_decl_f3_1320::gea_attributes_popoverStepIndex},
    {"popoverDragControl", &gea_class_decl_f3_1320::gea_present_popoverDragControl, &gea_class_decl_f3_1320::gea_attributes_popoverDragControl},
    {"playheadStep", &gea_class_decl_f3_1320::gea_present_playheadStep, &gea_class_decl_f3_1320::gea_attributes_playheadStep},
    {"stepPhase", &gea_class_decl_f3_1320::gea_present_stepPhase, &gea_class_decl_f3_1320::gea_attributes_stepPhase},
    {"cycleProgress", &gea_class_decl_f3_1320::gea_present_cycleProgress, &gea_class_decl_f3_1320::gea_attributes_cycleProgress},
    {"playingBank", &gea_class_decl_f3_1320::gea_present_playingBank, &gea_class_decl_f3_1320::gea_attributes_playingBank},
    {"pendingBank", &gea_class_decl_f3_1320::gea_present_pendingBank, &gea_class_decl_f3_1320::gea_attributes_pendingBank},
    {"hostSyncActive", &gea_class_decl_f3_1320::gea_present_hostSyncActive, &gea_class_decl_f3_1320::gea_attributes_hostSyncActive},
    {"isPlaying", &gea_class_decl_f3_1320::gea_present_isPlaying, &gea_class_decl_f3_1320::gea_attributes_isPlaying},
    {"envL", &gea_class_decl_f3_1320::gea_present_envL, &gea_class_decl_f3_1320::gea_attributes_envL},
    {"envR", &gea_class_decl_f3_1320::gea_present_envR, &gea_class_decl_f3_1320::gea_attributes_envR},
    {"stepEnabled", &gea_class_decl_f3_1320::gea_present_stepEnabled, &gea_class_decl_f3_1320::gea_attributes_stepEnabled},
    {"stepTie", &gea_class_decl_f3_1320::gea_present_stepTie, &gea_class_decl_f3_1320::gea_attributes_stepTie},
    {"stepRatchet", &gea_class_decl_f3_1320::gea_present_stepRatchet, &gea_class_decl_f3_1320::gea_attributes_stepRatchet},
    {"stepLevel", &gea_class_decl_f3_1320::gea_present_stepLevel, &gea_class_decl_f3_1320::gea_attributes_stepLevel},
    {"stepGateOverride", &gea_class_decl_f3_1320::gea_present_stepGateOverride, &gea_class_decl_f3_1320::gea_attributes_stepGateOverride},
    {"uiTimeMs", &gea_class_decl_f3_1320::gea_present_uiTimeMs, &gea_class_decl_f3_1320::gea_attributes_uiTimeMs},
    {"tapTimesMs", &gea_class_decl_f3_1320::gea_present_tapTimesMs, &gea_class_decl_f3_1320::gea_attributes_tapTimesMs},
    {"tapCount", &gea_class_decl_f3_1320::gea_present_tapCount, &gea_class_decl_f3_1320::gea_attributes_tapCount},
    {"tapLastMs", &gea_class_decl_f3_1320::gea_present_tapLastMs, &gea_class_decl_f3_1320::gea_attributes_tapLastMs},
    {"randomSeed", &gea_class_decl_f3_1320::gea_present_randomSeed, &gea_class_decl_f3_1320::gea_attributes_randomSeed},
    {"undoEnabled", &gea_class_decl_f3_1320::gea_present_undoEnabled, &gea_class_decl_f3_1320::gea_attributes_undoEnabled},
    {"undoTie", &gea_class_decl_f3_1320::gea_present_undoTie, &gea_class_decl_f3_1320::gea_attributes_undoTie},
    {"undoRatchet", &gea_class_decl_f3_1320::gea_present_undoRatchet, &gea_class_decl_f3_1320::gea_attributes_undoRatchet},
    {"undoLevel", &gea_class_decl_f3_1320::gea_present_undoLevel, &gea_class_decl_f3_1320::gea_attributes_undoLevel},
    {"undoGate", &gea_class_decl_f3_1320::gea_present_undoGate, &gea_class_decl_f3_1320::gea_attributes_undoGate},
    {"undoCursor", &gea_class_decl_f3_1320::gea_present_undoCursor, &gea_class_decl_f3_1320::gea_attributes_undoCursor},
    {"undoDepth", &gea_class_decl_f3_1320::gea_present_undoDepth, &gea_class_decl_f3_1320::gea_attributes_undoDepth},
    {"redoDepth", &gea_class_decl_f3_1320::gea_present_redoDepth, &gea_class_decl_f3_1320::gea_attributes_redoDepth},
    {"activeDragKnob", &gea_class_decl_f3_1320::gea_present_activeDragKnob, &gea_class_decl_f3_1320::gea_attributes_activeDragKnob},
    {"dragStartY", &gea_class_decl_f3_1320::gea_present_dragStartY, &gea_class_decl_f3_1320::gea_attributes_dragStartY},
    {"dragLastY", &gea_class_decl_f3_1320::gea_present_dragLastY, &gea_class_decl_f3_1320::gea_attributes_dragLastY},
    {"dragStartValue", &gea_class_decl_f3_1320::gea_present_dragStartValue, &gea_class_decl_f3_1320::gea_attributes_dragStartValue},
    {"dragCurrentValue", &gea_class_decl_f3_1320::gea_present_dragCurrentValue, &gea_class_decl_f3_1320::gea_attributes_dragCurrentValue},
    {"dragFineActive", &gea_class_decl_f3_1320::gea_present_dragFineActive, &gea_class_decl_f3_1320::gea_attributes_dragFineActive},
    {"stepDragMode", &gea_class_decl_f3_1320::gea_present_stepDragMode, &gea_class_decl_f3_1320::gea_attributes_stepDragMode},
    {"stepDragStartStep", &gea_class_decl_f3_1320::gea_present_stepDragStartStep, &gea_class_decl_f3_1320::gea_attributes_stepDragStartStep},
    {"stepDragStartX", &gea_class_decl_f3_1320::gea_present_stepDragStartX, &gea_class_decl_f3_1320::gea_attributes_stepDragStartX},
    {"stepDragStartY", &gea_class_decl_f3_1320::gea_present_stepDragStartY, &gea_class_decl_f3_1320::gea_attributes_stepDragStartY},
    {"stepDragStartLevel", &gea_class_decl_f3_1320::gea_present_stepDragStartLevel, &gea_class_decl_f3_1320::gea_attributes_stepDragStartLevel},
    {"stepDragPaintTarget", &gea_class_decl_f3_1320::gea_present_stepDragPaintTarget, &gea_class_decl_f3_1320::gea_attributes_stepDragPaintTarget},
    {"stepDragUndoPushed", &gea_class_decl_f3_1320::gea_present_stepDragUndoPushed, &gea_class_decl_f3_1320::gea_attributes_stepDragUndoPushed},
    {"stepDragPaintedMask", &gea_class_decl_f3_1320::gea_present_stepDragPaintedMask, &gea_class_decl_f3_1320::gea_attributes_stepDragPaintedMask},
    {"hoverTarget", &gea_class_decl_f3_1320::gea_present_hoverTarget, &gea_class_decl_f3_1320::gea_attributes_hoverTarget},
    {"pressedTarget", &gea_class_decl_f3_1320::gea_present_pressedTarget, &gea_class_decl_f3_1320::gea_attributes_pressedTarget},
    {"envelopeCache", &gea_class_decl_f3_1320::gea_present_envelopeCache, &gea_class_decl_f3_1320::gea_attributes_envelopeCache},
    {"envelopeRevision", &gea_class_decl_f3_1320::gea_present_envelopeRevision, &gea_class_decl_f3_1320::gea_attributes_envelopeRevision},
    {"events", &gea_class_decl_f3_1320::gea_present_events, &gea_class_decl_f3_1320::gea_attributes_events},
    {"dirtyRegion", &gea_class_decl_f3_1320::gea_present_dirtyRegion, &gea_class_decl_f3_1320::gea_attributes_dirtyRegion},
    {"dirty", &gea_class_decl_f3_1320::gea_present_dirty, &gea_class_decl_f3_1320::gea_attributes_dirty},
    {"revision", &gea_class_decl_f3_1320::gea_present_revision, &gea_class_decl_f3_1320::gea_attributes_revision},
  };
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("depth", self.gea_present_depth, self.gea_attributes_depth)
      || visit("gate", self.gea_present_gate, self.gea_attributes_gate)
      || visit("mix", self.gea_present_mix, self.gea_attributes_mix)
      || visit("swing", self.gea_present_swing, self.gea_attributes_swing)
      || visit("attackNorm", self.gea_present_attackNorm, self.gea_attributes_attackNorm)
      || visit("releaseNorm", self.gea_present_releaseNorm, self.gea_attributes_releaseNorm)
      || visit("outputNorm", self.gea_present_outputNorm, self.gea_attributes_outputNorm)
      || visit("internalBpm", self.gea_present_internalBpm, self.gea_attributes_internalBpm)
      || visit("effectiveBpm", self.gea_present_effectiveBpm, self.gea_attributes_effectiveBpm)
      || visit("syncEnabled", self.gea_present_syncEnabled, self.gea_attributes_syncEnabled)
      || visit("divisionIndex", self.gea_present_divisionIndex, self.gea_attributes_divisionIndex)
      || visit("activeLength", self.gea_present_activeLength, self.gea_attributes_activeLength)
      || visit("shapeId", self.gea_present_shapeId, self.gea_attributes_shapeId)
      || visit("stereoMode", self.gea_present_stereoMode, self.gea_attributes_stereoMode)
      || visit("stereoOffset", self.gea_present_stereoOffset, self.gea_attributes_stereoOffset)
      || visit("selectedBank", self.gea_present_selectedBank, self.gea_attributes_selectedBank)
      || visit("chainMode", self.gea_present_chainMode, self.gea_attributes_chainMode)
      || visit("quantize", self.gea_present_quantize, self.gea_attributes_quantize)
      || visit("bypass", self.gea_present_bypass, self.gea_attributes_bypass)
      || visit("presetIndex", self.gea_present_presetIndex, self.gea_attributes_presetIndex)
      || visit("presetModified", self.gea_present_presetModified, self.gea_attributes_presetModified)
      || visit("gridPage", self.gea_present_gridPage, self.gea_attributes_gridPage)
      || visit("editingChannel", self.gea_present_editingChannel, self.gea_attributes_editingChannel)
      || visit("openOverlay", self.gea_present_openOverlay, self.gea_attributes_openOverlay)
      || visit("popoverStepIndex", self.gea_present_popoverStepIndex, self.gea_attributes_popoverStepIndex)
      || visit("popoverDragControl", self.gea_present_popoverDragControl, self.gea_attributes_popoverDragControl)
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
      || visit("uiTimeMs", self.gea_present_uiTimeMs, self.gea_attributes_uiTimeMs)
      || visit("tapTimesMs", self.gea_present_tapTimesMs, self.gea_attributes_tapTimesMs)
      || visit("tapCount", self.gea_present_tapCount, self.gea_attributes_tapCount)
      || visit("tapLastMs", self.gea_present_tapLastMs, self.gea_attributes_tapLastMs)
      || visit("randomSeed", self.gea_present_randomSeed, self.gea_attributes_randomSeed)
      || visit("undoEnabled", self.gea_present_undoEnabled, self.gea_attributes_undoEnabled)
      || visit("undoTie", self.gea_present_undoTie, self.gea_attributes_undoTie)
      || visit("undoRatchet", self.gea_present_undoRatchet, self.gea_attributes_undoRatchet)
      || visit("undoLevel", self.gea_present_undoLevel, self.gea_attributes_undoLevel)
      || visit("undoGate", self.gea_present_undoGate, self.gea_attributes_undoGate)
      || visit("undoCursor", self.gea_present_undoCursor, self.gea_attributes_undoCursor)
      || visit("undoDepth", self.gea_present_undoDepth, self.gea_attributes_undoDepth)
      || visit("redoDepth", self.gea_present_redoDepth, self.gea_attributes_redoDepth)
      || visit("activeDragKnob", self.gea_present_activeDragKnob, self.gea_attributes_activeDragKnob)
      || visit("dragStartY", self.gea_present_dragStartY, self.gea_attributes_dragStartY)
      || visit("dragLastY", self.gea_present_dragLastY, self.gea_attributes_dragLastY)
      || visit("dragStartValue", self.gea_present_dragStartValue, self.gea_attributes_dragStartValue)
      || visit("dragCurrentValue", self.gea_present_dragCurrentValue, self.gea_attributes_dragCurrentValue)
      || visit("dragFineActive", self.gea_present_dragFineActive, self.gea_attributes_dragFineActive)
      || visit("stepDragMode", self.gea_present_stepDragMode, self.gea_attributes_stepDragMode)
      || visit("stepDragStartStep", self.gea_present_stepDragStartStep, self.gea_attributes_stepDragStartStep)
      || visit("stepDragStartX", self.gea_present_stepDragStartX, self.gea_attributes_stepDragStartX)
      || visit("stepDragStartY", self.gea_present_stepDragStartY, self.gea_attributes_stepDragStartY)
      || visit("stepDragStartLevel", self.gea_present_stepDragStartLevel, self.gea_attributes_stepDragStartLevel)
      || visit("stepDragPaintTarget", self.gea_present_stepDragPaintTarget, self.gea_attributes_stepDragPaintTarget)
      || visit("stepDragUndoPushed", self.gea_present_stepDragUndoPushed, self.gea_attributes_stepDragUndoPushed)
      || visit("stepDragPaintedMask", self.gea_present_stepDragPaintedMask, self.gea_attributes_stepDragPaintedMask)
      || visit("hoverTarget", self.gea_present_hoverTarget, self.gea_attributes_hoverTarget)
      || visit("pressedTarget", self.gea_present_pressedTarget, self.gea_attributes_pressedTarget)
      || visit("envelopeCache", self.gea_present_envelopeCache, self.gea_attributes_envelopeCache)
      || visit("envelopeRevision", self.gea_present_envelopeRevision, self.gea_attributes_envelopeRevision)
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
struct gea_class_decl_f7_175 final {
  static inline gea::Ref<gea::NativeClassMethodState> gea_method_state;
  long long hasDirty;
  long long isFull;
  long long x0;
  long long y0;
  long long x1;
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
  [[maybe_unused]] friend auto geaTraceRefs(const gea_class_decl_f7_175& value, gea::detail::RefVisitor& visitor)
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
struct gea_record_type_553 final {
  gea::CallableObject<double()> morse_ui_create;
  gea::CallableObject<double(double)> morse_ui_destroy;
  gea::CallableObject<double(double, double)> morse_ui_set_time_ms;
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
  gea::CallableObject<double(double)> morse_ui_cmd_overflow;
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
  gea::CallableObject<double(double)> morse_ui_poly_used;
  gea::CallableObject<double(double, double)> morse_ui_poly_x;
  gea::CallableObject<double(double, double)> morse_ui_poly_y;
  gea::CallableObject<double(double, double)> morse_ui_get_knob;
  gea::CallableObject<double(double)> morse_ui_get_bank;
  gea::CallableObject<double(double)> morse_ui_get_chain;
  gea::CallableObject<double(double)> morse_ui_get_division;
  gea::CallableObject<double(double)> morse_ui_get_length;
  gea::CallableObject<double(double)> morse_ui_get_bypass;
  gea::CallableObject<double(double)> morse_ui_get_preset;
  gea::CallableObject<double(double)> morse_ui_get_preset_modified;
  gea::CallableObject<double(double)> morse_ui_get_overlay;
  gea::CallableObject<double(double)> morse_ui_get_undo_depth;
  gea::CallableObject<double(double)> morse_ui_get_redo_depth;
  gea::CallableObject<double(double)> morse_ui_get_env_compute_count;
  gea::CallableObject<double(double, double)> morse_ui_get_env_curve_l;
  gea::CallableObject<double(double, double)> morse_ui_get_step_mode;
  gea::CallableObject<double(double, double)> morse_ui_get_step_tie;
  gea::CallableObject<double(double, double)> morse_ui_get_step_staccato;
  gea::CallableObject<double(double, double)> morse_ui_get_step_enabled;
  gea::CallableObject<double(double, double)> morse_ui_get_step_ratchet;
  gea::CallableObject<double(double, double)> morse_ui_get_step_level;
  gea::CallableObject<double(double, double)> morse_ui_get_step_gate_override;
  gea::CallableObject<double(double)> morse_ui_layout_knob_cx;
  gea::CallableObject<double(double)> morse_ui_layout_knob_cy;
  gea::CallableObject<double(double)> morse_ui_layout_step_x;
  gea::CallableObject<double(double)> morse_ui_layout_tie_gap_w;
  static inline bool gea_present_morse_ui_create = true;
  static inline bool gea_present_morse_ui_destroy = true;
  static inline bool gea_present_morse_ui_set_time_ms = true;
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
  static inline bool gea_present_morse_ui_cmd_overflow = true;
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
  static inline bool gea_present_morse_ui_poly_used = true;
  static inline bool gea_present_morse_ui_poly_x = true;
  static inline bool gea_present_morse_ui_poly_y = true;
  static inline bool gea_present_morse_ui_get_knob = true;
  static inline bool gea_present_morse_ui_get_bank = true;
  static inline bool gea_present_morse_ui_get_chain = true;
  static inline bool gea_present_morse_ui_get_division = true;
  static inline bool gea_present_morse_ui_get_length = true;
  static inline bool gea_present_morse_ui_get_bypass = true;
  static inline bool gea_present_morse_ui_get_preset = true;
  static inline bool gea_present_morse_ui_get_preset_modified = true;
  static inline bool gea_present_morse_ui_get_overlay = true;
  static inline bool gea_present_morse_ui_get_undo_depth = true;
  static inline bool gea_present_morse_ui_get_redo_depth = true;
  static inline bool gea_present_morse_ui_get_env_compute_count = true;
  static inline bool gea_present_morse_ui_get_env_curve_l = true;
  static inline bool gea_present_morse_ui_get_step_mode = true;
  static inline bool gea_present_morse_ui_get_step_tie = true;
  static inline bool gea_present_morse_ui_get_step_staccato = true;
  static inline bool gea_present_morse_ui_get_step_enabled = true;
  static inline bool gea_present_morse_ui_get_step_ratchet = true;
  static inline bool gea_present_morse_ui_get_step_level = true;
  static inline bool gea_present_morse_ui_get_step_gate_override = true;
  static inline bool gea_present_morse_ui_layout_knob_cx = true;
  static inline bool gea_present_morse_ui_layout_knob_cy = true;
  static inline bool gea_present_morse_ui_layout_step_x = true;
  static inline bool gea_present_morse_ui_layout_tie_gap_w = true;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_create;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_destroy;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_set_time_ms;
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
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_cmd_overflow;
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
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_poly_used;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_poly_x;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_poly_y;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_knob;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_bank;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_chain;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_division;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_length;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_bypass;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_preset;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_preset_modified;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_overlay;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_undo_depth;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_redo_depth;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_env_compute_count;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_env_curve_l;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_mode;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_tie;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_staccato;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_enabled;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_ratchet;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_level;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_get_step_gate_override;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_layout_knob_cx;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_layout_knob_cy;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_layout_step_x;
  static inline gea::NativeIndexAttributes gea_attributes_morse_ui_layout_tie_gap_w;
  [[maybe_unused]] friend auto geaTraceRefs(const gea_record_type_553& value, gea::detail::RefVisitor& visitor)
    -> std::bool_constant<gea::detail::TraceEdges<decltype(morse_ui_create)>::supported || gea::detail::TraceEdges<decltype(morse_ui_destroy)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_time_ms)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_down)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_move)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_up)>::supported || gea::detail::TraceEdges<decltype(morse_ui_pointer_cancel)>::supported || gea::detail::TraceEdges<decltype(morse_ui_wheel)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_host_param)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_knob)>::supported || gea::detail::TraceEdges<decltype(morse_ui_sync_step)>::supported || gea::detail::TraceEdges<decltype(morse_ui_set_playhead)>::supported || gea::detail::TraceEdges<decltype(morse_ui_update_telemetry)>::supported || gea::detail::TraceEdges<decltype(morse_ui_render)>::supported || gea::detail::TraceEdges<decltype(morse_ui_is_dirty)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_is_full)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_x)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_y)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_w)>::supported || gea::detail::TraceEdges<decltype(morse_ui_dirty_h)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_count)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_type)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_id_a)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_id_b)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_id_c)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_val_a)>::supported || gea::detail::TraceEdges<decltype(morse_ui_event_val_b)>::supported || gea::detail::TraceEdges<decltype(morse_ui_events_clear)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_count)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_overflow)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_opcode)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_x)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_y)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_w)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_h)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_p0)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_p1)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_color)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_color2)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_text_offset)>::supported || gea::detail::TraceEdges<decltype(morse_ui_cmd_text_length)>::supported || gea::detail::TraceEdges<decltype(morse_ui_text_arena_used)>::supported || gea::detail::TraceEdges<decltype(morse_ui_text_arena_char)>::supported || gea::detail::TraceEdges<decltype(morse_ui_poly_used)>::supported || gea::detail::TraceEdges<decltype(morse_ui_poly_x)>::supported || gea::detail::TraceEdges<decltype(morse_ui_poly_y)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_knob)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_bank)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_chain)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_division)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_length)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_bypass)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_preset)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_preset_modified)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_overlay)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_undo_depth)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_redo_depth)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_env_compute_count)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_env_curve_l)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_mode)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_tie)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_staccato)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_enabled)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_ratchet)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_level)>::supported || gea::detail::TraceEdges<decltype(morse_ui_get_step_gate_override)>::supported || gea::detail::TraceEdges<decltype(morse_ui_layout_knob_cx)>::supported || gea::detail::TraceEdges<decltype(morse_ui_layout_knob_cy)>::supported || gea::detail::TraceEdges<decltype(morse_ui_layout_step_x)>::supported || gea::detail::TraceEdges<decltype(morse_ui_layout_tie_gap_w)>::supported> {
    gea::detail::traceRefs(value.morse_ui_create, visitor);
    gea::detail::traceRefs(value.morse_ui_destroy, visitor);
    gea::detail::traceRefs(value.morse_ui_set_time_ms, visitor);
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
    gea::detail::traceRefs(value.morse_ui_cmd_overflow, visitor);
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
    gea::detail::traceRefs(value.morse_ui_poly_used, visitor);
    gea::detail::traceRefs(value.morse_ui_poly_x, visitor);
    gea::detail::traceRefs(value.morse_ui_poly_y, visitor);
    gea::detail::traceRefs(value.morse_ui_get_knob, visitor);
    gea::detail::traceRefs(value.morse_ui_get_bank, visitor);
    gea::detail::traceRefs(value.morse_ui_get_chain, visitor);
    gea::detail::traceRefs(value.morse_ui_get_division, visitor);
    gea::detail::traceRefs(value.morse_ui_get_length, visitor);
    gea::detail::traceRefs(value.morse_ui_get_bypass, visitor);
    gea::detail::traceRefs(value.morse_ui_get_preset, visitor);
    gea::detail::traceRefs(value.morse_ui_get_preset_modified, visitor);
    gea::detail::traceRefs(value.morse_ui_get_overlay, visitor);
    gea::detail::traceRefs(value.morse_ui_get_undo_depth, visitor);
    gea::detail::traceRefs(value.morse_ui_get_redo_depth, visitor);
    gea::detail::traceRefs(value.morse_ui_get_env_compute_count, visitor);
    gea::detail::traceRefs(value.morse_ui_get_env_curve_l, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_mode, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_tie, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_staccato, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_enabled, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_ratchet, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_level, visitor);
    gea::detail::traceRefs(value.morse_ui_get_step_gate_override, visitor);
    gea::detail::traceRefs(value.morse_ui_layout_knob_cx, visitor);
    gea::detail::traceRefs(value.morse_ui_layout_knob_cy, visitor);
    gea::detail::traceRefs(value.morse_ui_layout_step_x, visitor);
    gea::detail::traceRefs(value.morse_ui_layout_tie_gap_w, visitor);
    return {};
  }
  inline static constexpr gea::detail::NativeStringFieldMetadata<gea_record_type_553> gea_stringFieldMetadata[] = {
    {"morse_ui_create", &gea_record_type_553::gea_present_morse_ui_create, &gea_record_type_553::gea_attributes_morse_ui_create},
    {"morse_ui_destroy", &gea_record_type_553::gea_present_morse_ui_destroy, &gea_record_type_553::gea_attributes_morse_ui_destroy},
    {"morse_ui_set_time_ms", &gea_record_type_553::gea_present_morse_ui_set_time_ms, &gea_record_type_553::gea_attributes_morse_ui_set_time_ms},
    {"morse_ui_pointer_down", &gea_record_type_553::gea_present_morse_ui_pointer_down, &gea_record_type_553::gea_attributes_morse_ui_pointer_down},
    {"morse_ui_pointer_move", &gea_record_type_553::gea_present_morse_ui_pointer_move, &gea_record_type_553::gea_attributes_morse_ui_pointer_move},
    {"morse_ui_pointer_up", &gea_record_type_553::gea_present_morse_ui_pointer_up, &gea_record_type_553::gea_attributes_morse_ui_pointer_up},
    {"morse_ui_pointer_cancel", &gea_record_type_553::gea_present_morse_ui_pointer_cancel, &gea_record_type_553::gea_attributes_morse_ui_pointer_cancel},
    {"morse_ui_wheel", &gea_record_type_553::gea_present_morse_ui_wheel, &gea_record_type_553::gea_attributes_morse_ui_wheel},
    {"morse_ui_set_host_param", &gea_record_type_553::gea_present_morse_ui_set_host_param, &gea_record_type_553::gea_attributes_morse_ui_set_host_param},
    {"morse_ui_set_knob", &gea_record_type_553::gea_present_morse_ui_set_knob, &gea_record_type_553::gea_attributes_morse_ui_set_knob},
    {"morse_ui_sync_step", &gea_record_type_553::gea_present_morse_ui_sync_step, &gea_record_type_553::gea_attributes_morse_ui_sync_step},
    {"morse_ui_set_playhead", &gea_record_type_553::gea_present_morse_ui_set_playhead, &gea_record_type_553::gea_attributes_morse_ui_set_playhead},
    {"morse_ui_update_telemetry", &gea_record_type_553::gea_present_morse_ui_update_telemetry, &gea_record_type_553::gea_attributes_morse_ui_update_telemetry},
    {"morse_ui_render", &gea_record_type_553::gea_present_morse_ui_render, &gea_record_type_553::gea_attributes_morse_ui_render},
    {"morse_ui_is_dirty", &gea_record_type_553::gea_present_morse_ui_is_dirty, &gea_record_type_553::gea_attributes_morse_ui_is_dirty},
    {"morse_ui_dirty_is_full", &gea_record_type_553::gea_present_morse_ui_dirty_is_full, &gea_record_type_553::gea_attributes_morse_ui_dirty_is_full},
    {"morse_ui_dirty_x", &gea_record_type_553::gea_present_morse_ui_dirty_x, &gea_record_type_553::gea_attributes_morse_ui_dirty_x},
    {"morse_ui_dirty_y", &gea_record_type_553::gea_present_morse_ui_dirty_y, &gea_record_type_553::gea_attributes_morse_ui_dirty_y},
    {"morse_ui_dirty_w", &gea_record_type_553::gea_present_morse_ui_dirty_w, &gea_record_type_553::gea_attributes_morse_ui_dirty_w},
    {"morse_ui_dirty_h", &gea_record_type_553::gea_present_morse_ui_dirty_h, &gea_record_type_553::gea_attributes_morse_ui_dirty_h},
    {"morse_ui_event_count", &gea_record_type_553::gea_present_morse_ui_event_count, &gea_record_type_553::gea_attributes_morse_ui_event_count},
    {"morse_ui_event_type", &gea_record_type_553::gea_present_morse_ui_event_type, &gea_record_type_553::gea_attributes_morse_ui_event_type},
    {"morse_ui_event_id_a", &gea_record_type_553::gea_present_morse_ui_event_id_a, &gea_record_type_553::gea_attributes_morse_ui_event_id_a},
    {"morse_ui_event_id_b", &gea_record_type_553::gea_present_morse_ui_event_id_b, &gea_record_type_553::gea_attributes_morse_ui_event_id_b},
    {"morse_ui_event_id_c", &gea_record_type_553::gea_present_morse_ui_event_id_c, &gea_record_type_553::gea_attributes_morse_ui_event_id_c},
    {"morse_ui_event_val_a", &gea_record_type_553::gea_present_morse_ui_event_val_a, &gea_record_type_553::gea_attributes_morse_ui_event_val_a},
    {"morse_ui_event_val_b", &gea_record_type_553::gea_present_morse_ui_event_val_b, &gea_record_type_553::gea_attributes_morse_ui_event_val_b},
    {"morse_ui_events_clear", &gea_record_type_553::gea_present_morse_ui_events_clear, &gea_record_type_553::gea_attributes_morse_ui_events_clear},
    {"morse_ui_cmd_count", &gea_record_type_553::gea_present_morse_ui_cmd_count, &gea_record_type_553::gea_attributes_morse_ui_cmd_count},
    {"morse_ui_cmd_overflow", &gea_record_type_553::gea_present_morse_ui_cmd_overflow, &gea_record_type_553::gea_attributes_morse_ui_cmd_overflow},
    {"morse_ui_cmd_opcode", &gea_record_type_553::gea_present_morse_ui_cmd_opcode, &gea_record_type_553::gea_attributes_morse_ui_cmd_opcode},
    {"morse_ui_cmd_x", &gea_record_type_553::gea_present_morse_ui_cmd_x, &gea_record_type_553::gea_attributes_morse_ui_cmd_x},
    {"morse_ui_cmd_y", &gea_record_type_553::gea_present_morse_ui_cmd_y, &gea_record_type_553::gea_attributes_morse_ui_cmd_y},
    {"morse_ui_cmd_w", &gea_record_type_553::gea_present_morse_ui_cmd_w, &gea_record_type_553::gea_attributes_morse_ui_cmd_w},
    {"morse_ui_cmd_h", &gea_record_type_553::gea_present_morse_ui_cmd_h, &gea_record_type_553::gea_attributes_morse_ui_cmd_h},
    {"morse_ui_cmd_p0", &gea_record_type_553::gea_present_morse_ui_cmd_p0, &gea_record_type_553::gea_attributes_morse_ui_cmd_p0},
    {"morse_ui_cmd_p1", &gea_record_type_553::gea_present_morse_ui_cmd_p1, &gea_record_type_553::gea_attributes_morse_ui_cmd_p1},
    {"morse_ui_cmd_color", &gea_record_type_553::gea_present_morse_ui_cmd_color, &gea_record_type_553::gea_attributes_morse_ui_cmd_color},
    {"morse_ui_cmd_color2", &gea_record_type_553::gea_present_morse_ui_cmd_color2, &gea_record_type_553::gea_attributes_morse_ui_cmd_color2},
    {"morse_ui_cmd_text_offset", &gea_record_type_553::gea_present_morse_ui_cmd_text_offset, &gea_record_type_553::gea_attributes_morse_ui_cmd_text_offset},
    {"morse_ui_cmd_text_length", &gea_record_type_553::gea_present_morse_ui_cmd_text_length, &gea_record_type_553::gea_attributes_morse_ui_cmd_text_length},
    {"morse_ui_text_arena_used", &gea_record_type_553::gea_present_morse_ui_text_arena_used, &gea_record_type_553::gea_attributes_morse_ui_text_arena_used},
    {"morse_ui_text_arena_char", &gea_record_type_553::gea_present_morse_ui_text_arena_char, &gea_record_type_553::gea_attributes_morse_ui_text_arena_char},
    {"morse_ui_poly_used", &gea_record_type_553::gea_present_morse_ui_poly_used, &gea_record_type_553::gea_attributes_morse_ui_poly_used},
    {"morse_ui_poly_x", &gea_record_type_553::gea_present_morse_ui_poly_x, &gea_record_type_553::gea_attributes_morse_ui_poly_x},
    {"morse_ui_poly_y", &gea_record_type_553::gea_present_morse_ui_poly_y, &gea_record_type_553::gea_attributes_morse_ui_poly_y},
    {"morse_ui_get_knob", &gea_record_type_553::gea_present_morse_ui_get_knob, &gea_record_type_553::gea_attributes_morse_ui_get_knob},
    {"morse_ui_get_bank", &gea_record_type_553::gea_present_morse_ui_get_bank, &gea_record_type_553::gea_attributes_morse_ui_get_bank},
    {"morse_ui_get_chain", &gea_record_type_553::gea_present_morse_ui_get_chain, &gea_record_type_553::gea_attributes_morse_ui_get_chain},
    {"morse_ui_get_division", &gea_record_type_553::gea_present_morse_ui_get_division, &gea_record_type_553::gea_attributes_morse_ui_get_division},
    {"morse_ui_get_length", &gea_record_type_553::gea_present_morse_ui_get_length, &gea_record_type_553::gea_attributes_morse_ui_get_length},
    {"morse_ui_get_bypass", &gea_record_type_553::gea_present_morse_ui_get_bypass, &gea_record_type_553::gea_attributes_morse_ui_get_bypass},
    {"morse_ui_get_preset", &gea_record_type_553::gea_present_morse_ui_get_preset, &gea_record_type_553::gea_attributes_morse_ui_get_preset},
    {"morse_ui_get_preset_modified", &gea_record_type_553::gea_present_morse_ui_get_preset_modified, &gea_record_type_553::gea_attributes_morse_ui_get_preset_modified},
    {"morse_ui_get_overlay", &gea_record_type_553::gea_present_morse_ui_get_overlay, &gea_record_type_553::gea_attributes_morse_ui_get_overlay},
    {"morse_ui_get_undo_depth", &gea_record_type_553::gea_present_morse_ui_get_undo_depth, &gea_record_type_553::gea_attributes_morse_ui_get_undo_depth},
    {"morse_ui_get_redo_depth", &gea_record_type_553::gea_present_morse_ui_get_redo_depth, &gea_record_type_553::gea_attributes_morse_ui_get_redo_depth},
    {"morse_ui_get_env_compute_count", &gea_record_type_553::gea_present_morse_ui_get_env_compute_count, &gea_record_type_553::gea_attributes_morse_ui_get_env_compute_count},
    {"morse_ui_get_env_curve_l", &gea_record_type_553::gea_present_morse_ui_get_env_curve_l, &gea_record_type_553::gea_attributes_morse_ui_get_env_curve_l},
    {"morse_ui_get_step_mode", &gea_record_type_553::gea_present_morse_ui_get_step_mode, &gea_record_type_553::gea_attributes_morse_ui_get_step_mode},
    {"morse_ui_get_step_tie", &gea_record_type_553::gea_present_morse_ui_get_step_tie, &gea_record_type_553::gea_attributes_morse_ui_get_step_tie},
    {"morse_ui_get_step_staccato", &gea_record_type_553::gea_present_morse_ui_get_step_staccato, &gea_record_type_553::gea_attributes_morse_ui_get_step_staccato},
    {"morse_ui_get_step_enabled", &gea_record_type_553::gea_present_morse_ui_get_step_enabled, &gea_record_type_553::gea_attributes_morse_ui_get_step_enabled},
    {"morse_ui_get_step_ratchet", &gea_record_type_553::gea_present_morse_ui_get_step_ratchet, &gea_record_type_553::gea_attributes_morse_ui_get_step_ratchet},
    {"morse_ui_get_step_level", &gea_record_type_553::gea_present_morse_ui_get_step_level, &gea_record_type_553::gea_attributes_morse_ui_get_step_level},
    {"morse_ui_get_step_gate_override", &gea_record_type_553::gea_present_morse_ui_get_step_gate_override, &gea_record_type_553::gea_attributes_morse_ui_get_step_gate_override},
    {"morse_ui_layout_knob_cx", &gea_record_type_553::gea_present_morse_ui_layout_knob_cx, &gea_record_type_553::gea_attributes_morse_ui_layout_knob_cx},
    {"morse_ui_layout_knob_cy", &gea_record_type_553::gea_present_morse_ui_layout_knob_cy, &gea_record_type_553::gea_attributes_morse_ui_layout_knob_cy},
    {"morse_ui_layout_step_x", &gea_record_type_553::gea_present_morse_ui_layout_step_x, &gea_record_type_553::gea_attributes_morse_ui_layout_step_x},
    {"morse_ui_layout_tie_gap_w", &gea_record_type_553::gea_present_morse_ui_layout_tie_gap_w, &gea_record_type_553::gea_attributes_morse_ui_layout_tie_gap_w},
  };
  template <typename Self, typename F> static bool gea_eachOwnField(Self& self, F&& visit) {
    return visit("morse_ui_create", self.gea_present_morse_ui_create, self.gea_attributes_morse_ui_create)
      || visit("morse_ui_destroy", self.gea_present_morse_ui_destroy, self.gea_attributes_morse_ui_destroy)
      || visit("morse_ui_set_time_ms", self.gea_present_morse_ui_set_time_ms, self.gea_attributes_morse_ui_set_time_ms)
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
      || visit("morse_ui_cmd_overflow", self.gea_present_morse_ui_cmd_overflow, self.gea_attributes_morse_ui_cmd_overflow)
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
      || visit("morse_ui_poly_used", self.gea_present_morse_ui_poly_used, self.gea_attributes_morse_ui_poly_used)
      || visit("morse_ui_poly_x", self.gea_present_morse_ui_poly_x, self.gea_attributes_morse_ui_poly_x)
      || visit("morse_ui_poly_y", self.gea_present_morse_ui_poly_y, self.gea_attributes_morse_ui_poly_y)
      || visit("morse_ui_get_knob", self.gea_present_morse_ui_get_knob, self.gea_attributes_morse_ui_get_knob)
      || visit("morse_ui_get_bank", self.gea_present_morse_ui_get_bank, self.gea_attributes_morse_ui_get_bank)
      || visit("morse_ui_get_chain", self.gea_present_morse_ui_get_chain, self.gea_attributes_morse_ui_get_chain)
      || visit("morse_ui_get_division", self.gea_present_morse_ui_get_division, self.gea_attributes_morse_ui_get_division)
      || visit("morse_ui_get_length", self.gea_present_morse_ui_get_length, self.gea_attributes_morse_ui_get_length)
      || visit("morse_ui_get_bypass", self.gea_present_morse_ui_get_bypass, self.gea_attributes_morse_ui_get_bypass)
      || visit("morse_ui_get_preset", self.gea_present_morse_ui_get_preset, self.gea_attributes_morse_ui_get_preset)
      || visit("morse_ui_get_preset_modified", self.gea_present_morse_ui_get_preset_modified, self.gea_attributes_morse_ui_get_preset_modified)
      || visit("morse_ui_get_overlay", self.gea_present_morse_ui_get_overlay, self.gea_attributes_morse_ui_get_overlay)
      || visit("morse_ui_get_undo_depth", self.gea_present_morse_ui_get_undo_depth, self.gea_attributes_morse_ui_get_undo_depth)
      || visit("morse_ui_get_redo_depth", self.gea_present_morse_ui_get_redo_depth, self.gea_attributes_morse_ui_get_redo_depth)
      || visit("morse_ui_get_env_compute_count", self.gea_present_morse_ui_get_env_compute_count, self.gea_attributes_morse_ui_get_env_compute_count)
      || visit("morse_ui_get_env_curve_l", self.gea_present_morse_ui_get_env_curve_l, self.gea_attributes_morse_ui_get_env_curve_l)
      || visit("morse_ui_get_step_mode", self.gea_present_morse_ui_get_step_mode, self.gea_attributes_morse_ui_get_step_mode)
      || visit("morse_ui_get_step_tie", self.gea_present_morse_ui_get_step_tie, self.gea_attributes_morse_ui_get_step_tie)
      || visit("morse_ui_get_step_staccato", self.gea_present_morse_ui_get_step_staccato, self.gea_attributes_morse_ui_get_step_staccato)
      || visit("morse_ui_get_step_enabled", self.gea_present_morse_ui_get_step_enabled, self.gea_attributes_morse_ui_get_step_enabled)
      || visit("morse_ui_get_step_ratchet", self.gea_present_morse_ui_get_step_ratchet, self.gea_attributes_morse_ui_get_step_ratchet)
      || visit("morse_ui_get_step_level", self.gea_present_morse_ui_get_step_level, self.gea_attributes_morse_ui_get_step_level)
      || visit("morse_ui_get_step_gate_override", self.gea_present_morse_ui_get_step_gate_override, self.gea_attributes_morse_ui_get_step_gate_override)
      || visit("morse_ui_layout_knob_cx", self.gea_present_morse_ui_layout_knob_cx, self.gea_attributes_morse_ui_layout_knob_cx)
      || visit("morse_ui_layout_knob_cy", self.gea_present_morse_ui_layout_knob_cy, self.gea_attributes_morse_ui_layout_knob_cy)
      || visit("morse_ui_layout_step_x", self.gea_present_morse_ui_layout_step_x, self.gea_attributes_morse_ui_layout_step_x)
      || visit("morse_ui_layout_tie_gap_w", self.gea_present_morse_ui_layout_tie_gap_w, self.gea_attributes_morse_ui_layout_tie_gap_w);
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
gea::ConstructorObject<gea::Ref<gea_class_decl_f0_669>()> gea_global_decl_f0_669;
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
gea::CallableObject<double(gea::Ref<gea::TypedArray<int32_t>>, double, double)> gea_global_decl_f1_72;
gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)> gea_global_decl_f1_798;
long long gea_global_decl_f10_10;
long long gea_global_decl_f10_16;
long long gea_global_decl_f10_22;
long long gea_global_decl_f10_28;
gea::CallableObject<bool(double, double)> gea_global_decl_f10_31;
gea::CallableObject<double(double, double, bool)> gea_global_decl_f10_51;
long long gea_global_decl_f11_10;
long long gea_global_decl_f11_100;
long long gea_global_decl_f11_106;
long long gea_global_decl_f11_112;
gea::ConstructorObject<gea::Ref<gea_class_decl_f11_115>()> gea_global_decl_f11_115;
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
double gea_global_decl_f12_40;
double gea_global_decl_f12_51;
gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, std::string, bool, bool, bool, gea::Optional<bool>, gea::Optional<bool>)> gea_global_decl_f12_59;
gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, gea::Optional<bool>, gea::Optional<double>)> gea_global_decl_f13_37;
gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, bool, bool, gea::Optional<bool>, gea::Optional<double>, gea::Optional<double>, gea::Optional<bool>)> gea_global_decl_f13_99;
long long gea_global_decl_f14_10;
long long gea_global_decl_f14_100;
long long gea_global_decl_f14_106;
long long gea_global_decl_f14_112;
long long gea_global_decl_f14_118;
long long gea_global_decl_f14_124;
long long gea_global_decl_f14_130;
long long gea_global_decl_f14_136;
long long gea_global_decl_f14_148;
long long gea_global_decl_f14_154;
long long gea_global_decl_f14_16;
long long gea_global_decl_f14_160;
long long gea_global_decl_f14_172;
long long gea_global_decl_f14_184;
long long gea_global_decl_f14_190;
long long gea_global_decl_f14_196;
long long gea_global_decl_f14_202;
long long gea_global_decl_f14_208;
long long gea_global_decl_f14_214;
long long gea_global_decl_f14_22;
long long gea_global_decl_f14_220;
long long gea_global_decl_f14_226;
long long gea_global_decl_f14_232;
long long gea_global_decl_f14_238;
long long gea_global_decl_f14_28;
long long gea_global_decl_f14_34;
long long gea_global_decl_f14_4;
long long gea_global_decl_f14_40;
long long gea_global_decl_f14_46;
long long gea_global_decl_f14_52;
long long gea_global_decl_f14_58;
long long gea_global_decl_f14_64;
long long gea_global_decl_f14_70;
long long gea_global_decl_f14_76;
long long gea_global_decl_f14_82;
long long gea_global_decl_f14_88;
long long gea_global_decl_f14_94;
gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, bool, gea::Optional<double>, gea::Optional<double>)> gea_global_decl_f15_282;
gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, bool, bool, bool, gea::Optional<double>, gea::Optional<double>, gea::Optional<double>, gea::Optional<bool>, gea::Optional<double>)> gea_global_decl_f15_39;
long long gea_global_decl_f16_10;
long long gea_global_decl_f16_16;
long long gea_global_decl_f16_22;
long long gea_global_decl_f16_28;
long long gea_global_decl_f16_34;
long long gea_global_decl_f16_40;
long long gea_global_decl_f16_46;
long long gea_global_decl_f16_52;
gea::ConstructorObject<gea::Ref<gea_class_decl_f16_55>()> gea_global_decl_f16_55;
gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, double, double, double)> gea_global_decl_f17_47;
long long gea_global_decl_f18_585;
gea::CallableObject<double(double)> gea_global_decl_f18_588;
gea::ConstructorObject<gea::Ref<gea_class_decl_f18_646>()> gea_global_decl_f18_646;
long long gea_global_decl_f19_1005;
long long gea_global_decl_f19_1011;
long long gea_global_decl_f19_1017;
long long gea_global_decl_f19_1023;
long long gea_global_decl_f19_1029;
long long gea_global_decl_f19_1035;
long long gea_global_decl_f19_1041;
long long gea_global_decl_f19_1047;
long long gea_global_decl_f19_105;
long long gea_global_decl_f19_1053;
long long gea_global_decl_f19_1059;
long long gea_global_decl_f19_1065;
long long gea_global_decl_f19_1071;
long long gea_global_decl_f19_1077;
long long gea_global_decl_f19_1083;
long long gea_global_decl_f19_1089;
long long gea_global_decl_f19_1095;
long long gea_global_decl_f19_1101;
long long gea_global_decl_f19_1107;
long long gea_global_decl_f19_111;
long long gea_global_decl_f19_1113;
long long gea_global_decl_f19_1119;
long long gea_global_decl_f19_1125;
long long gea_global_decl_f19_1131;
long long gea_global_decl_f19_1137;
long long gea_global_decl_f19_1143;
long long gea_global_decl_f19_1149;
long long gea_global_decl_f19_1155;
long long gea_global_decl_f19_1161;
long long gea_global_decl_f19_1167;
long long gea_global_decl_f19_117;
long long gea_global_decl_f19_1173;
long long gea_global_decl_f19_1179;
long long gea_global_decl_f19_1185;
long long gea_global_decl_f19_1191;
long long gea_global_decl_f19_1197;
long long gea_global_decl_f19_1203;
long long gea_global_decl_f19_1209;
long long gea_global_decl_f19_1215;
long long gea_global_decl_f19_1221;
long long gea_global_decl_f19_1227;
long long gea_global_decl_f19_123;
long long gea_global_decl_f19_1233;
long long gea_global_decl_f19_1239;
long long gea_global_decl_f19_1245;
long long gea_global_decl_f19_1251;
long long gea_global_decl_f19_1257;
long long gea_global_decl_f19_1275;
long long gea_global_decl_f19_1281;
long long gea_global_decl_f19_1287;
long long gea_global_decl_f19_129;
long long gea_global_decl_f19_1293;
long long gea_global_decl_f19_1305;
long long gea_global_decl_f19_1311;
long long gea_global_decl_f19_1317;
long long gea_global_decl_f19_1323;
long long gea_global_decl_f19_1329;
long long gea_global_decl_f19_1335;
long long gea_global_decl_f19_1341;
long long gea_global_decl_f19_1347;
long long gea_global_decl_f19_135;
long long gea_global_decl_f19_1353;
long long gea_global_decl_f19_1359;
long long gea_global_decl_f19_1365;
long long gea_global_decl_f19_1371;
long long gea_global_decl_f19_1377;
long long gea_global_decl_f19_1383;
long long gea_global_decl_f19_1389;
long long gea_global_decl_f19_1395;
long long gea_global_decl_f19_1401;
long long gea_global_decl_f19_1407;
long long gea_global_decl_f19_141;
long long gea_global_decl_f19_1413;
long long gea_global_decl_f19_1419;
long long gea_global_decl_f19_1425;
long long gea_global_decl_f19_1431;
long long gea_global_decl_f19_1437;
long long gea_global_decl_f19_1443;
long long gea_global_decl_f19_1449;
long long gea_global_decl_f19_1455;
long long gea_global_decl_f19_1461;
long long gea_global_decl_f19_1467;
long long gea_global_decl_f19_147;
long long gea_global_decl_f19_1473;
long long gea_global_decl_f19_1479;
long long gea_global_decl_f19_1485;
long long gea_global_decl_f19_1491;
long long gea_global_decl_f19_1497;
long long gea_global_decl_f19_15;
long long gea_global_decl_f19_1503;
long long gea_global_decl_f19_1509;
long long gea_global_decl_f19_1515;
long long gea_global_decl_f19_1521;
long long gea_global_decl_f19_1527;
long long gea_global_decl_f19_153;
long long gea_global_decl_f19_1533;
long long gea_global_decl_f19_1539;
long long gea_global_decl_f19_1545;
long long gea_global_decl_f19_1551;
long long gea_global_decl_f19_1557;
long long gea_global_decl_f19_1563;
long long gea_global_decl_f19_1569;
long long gea_global_decl_f19_1575;
long long gea_global_decl_f19_1581;
long long gea_global_decl_f19_1587;
long long gea_global_decl_f19_159;
long long gea_global_decl_f19_1593;
long long gea_global_decl_f19_1599;
long long gea_global_decl_f19_1605;
long long gea_global_decl_f19_1611;
long long gea_global_decl_f19_1617;
long long gea_global_decl_f19_1623;
long long gea_global_decl_f19_1629;
long long gea_global_decl_f19_1635;
long long gea_global_decl_f19_1641;
long long gea_global_decl_f19_1647;
long long gea_global_decl_f19_165;
long long gea_global_decl_f19_1653;
gea::CallableObject<double(double)> gea_global_decl_f19_1656;
gea::CallableObject<double(double)> gea_global_decl_f19_1708;
long long gea_global_decl_f19_171;
gea::CallableObject<double(double)> gea_global_decl_f19_1760;
long long gea_global_decl_f19_177;
gea::CallableObject<double(double)> gea_global_decl_f19_1778;
gea::CallableObject<double(double)> gea_global_decl_f19_1816;
long long gea_global_decl_f19_183;
gea::CallableObject<double(double)> gea_global_decl_f19_1847;
long long gea_global_decl_f19_189;
gea::CallableObject<double()> gea_global_decl_f19_1926;
long long gea_global_decl_f19_195;
long long gea_global_decl_f19_201;
long long gea_global_decl_f19_207;
long long gea_global_decl_f19_213;
long long gea_global_decl_f19_219;
long long gea_global_decl_f19_225;
long long gea_global_decl_f19_231;
long long gea_global_decl_f19_237;
long long gea_global_decl_f19_243;
long long gea_global_decl_f19_249;
long long gea_global_decl_f19_255;
long long gea_global_decl_f19_261;
long long gea_global_decl_f19_267;
long long gea_global_decl_f19_273;
long long gea_global_decl_f19_279;
long long gea_global_decl_f19_285;
long long gea_global_decl_f19_291;
long long gea_global_decl_f19_297;
long long gea_global_decl_f19_303;
long long gea_global_decl_f19_309;
long long gea_global_decl_f19_315;
long long gea_global_decl_f19_321;
long long gea_global_decl_f19_327;
long long gea_global_decl_f19_333;
long long gea_global_decl_f19_339;
long long gea_global_decl_f19_345;
long long gea_global_decl_f19_351;
long long gea_global_decl_f19_357;
long long gea_global_decl_f19_363;
long long gea_global_decl_f19_369;
long long gea_global_decl_f19_375;
long long gea_global_decl_f19_381;
long long gea_global_decl_f19_387;
long long gea_global_decl_f19_393;
long long gea_global_decl_f19_399;
long long gea_global_decl_f19_405;
long long gea_global_decl_f19_411;
long long gea_global_decl_f19_417;
long long gea_global_decl_f19_423;
long long gea_global_decl_f19_429;
long long gea_global_decl_f19_435;
long long gea_global_decl_f19_441;
long long gea_global_decl_f19_447;
long long gea_global_decl_f19_45;
long long gea_global_decl_f19_453;
long long gea_global_decl_f19_459;
long long gea_global_decl_f19_465;
long long gea_global_decl_f19_471;
long long gea_global_decl_f19_477;
long long gea_global_decl_f19_483;
long long gea_global_decl_f19_489;
long long gea_global_decl_f19_495;
long long gea_global_decl_f19_501;
long long gea_global_decl_f19_507;
long long gea_global_decl_f19_513;
long long gea_global_decl_f19_519;
long long gea_global_decl_f19_525;
long long gea_global_decl_f19_531;
long long gea_global_decl_f19_537;
long long gea_global_decl_f19_543;
long long gea_global_decl_f19_549;
long long gea_global_decl_f19_555;
long long gea_global_decl_f19_561;
long long gea_global_decl_f19_567;
long long gea_global_decl_f19_57;
long long gea_global_decl_f19_573;
long long gea_global_decl_f19_579;
long long gea_global_decl_f19_585;
long long gea_global_decl_f19_591;
long long gea_global_decl_f19_597;
long long gea_global_decl_f19_603;
long long gea_global_decl_f19_609;
long long gea_global_decl_f19_615;
long long gea_global_decl_f19_621;
long long gea_global_decl_f19_627;
long long gea_global_decl_f19_63;
long long gea_global_decl_f19_633;
long long gea_global_decl_f19_639;
long long gea_global_decl_f19_645;
long long gea_global_decl_f19_651;
long long gea_global_decl_f19_657;
long long gea_global_decl_f19_663;
long long gea_global_decl_f19_669;
long long gea_global_decl_f19_675;
long long gea_global_decl_f19_681;
long long gea_global_decl_f19_687;
long long gea_global_decl_f19_69;
long long gea_global_decl_f19_693;
long long gea_global_decl_f19_699;
long long gea_global_decl_f19_705;
long long gea_global_decl_f19_711;
long long gea_global_decl_f19_717;
long long gea_global_decl_f19_723;
long long gea_global_decl_f19_729;
long long gea_global_decl_f19_735;
long long gea_global_decl_f19_741;
long long gea_global_decl_f19_747;
long long gea_global_decl_f19_75;
long long gea_global_decl_f19_753;
long long gea_global_decl_f19_759;
long long gea_global_decl_f19_765;
long long gea_global_decl_f19_771;
double gea_global_decl_f19_777;
long long gea_global_decl_f19_783;
long long gea_global_decl_f19_789;
long long gea_global_decl_f19_795;
long long gea_global_decl_f19_801;
long long gea_global_decl_f19_807;
long long gea_global_decl_f19_81;
long long gea_global_decl_f19_813;
long long gea_global_decl_f19_819;
long long gea_global_decl_f19_825;
long long gea_global_decl_f19_831;
long long gea_global_decl_f19_837;
long long gea_global_decl_f19_843;
long long gea_global_decl_f19_849;
long long gea_global_decl_f19_855;
long long gea_global_decl_f19_861;
long long gea_global_decl_f19_867;
long long gea_global_decl_f19_87;
long long gea_global_decl_f19_873;
long long gea_global_decl_f19_879;
long long gea_global_decl_f19_885;
long long gea_global_decl_f19_891;
long long gea_global_decl_f19_897;
long long gea_global_decl_f19_9;
long long gea_global_decl_f19_903;
long long gea_global_decl_f19_909;
long long gea_global_decl_f19_915;
long long gea_global_decl_f19_921;
long long gea_global_decl_f19_927;
long long gea_global_decl_f19_93;
long long gea_global_decl_f19_933;
long long gea_global_decl_f19_939;
long long gea_global_decl_f19_945;
long long gea_global_decl_f19_951;
long long gea_global_decl_f19_957;
long long gea_global_decl_f19_963;
long long gea_global_decl_f19_969;
long long gea_global_decl_f19_975;
long long gea_global_decl_f19_981;
long long gea_global_decl_f19_987;
long long gea_global_decl_f19_99;
long long gea_global_decl_f19_993;
long long gea_global_decl_f19_999;
long long gea_global_decl_f2_12;
gea::ConstructorObject<gea::Ref<gea_class_decl_f2_1577>()> gea_global_decl_f2_1577;
long long gea_global_decl_f2_18;
gea::CallableObject<double(double, double, double, double, double)> gea_global_decl_f2_193;
double gea_global_decl_f2_23;
double gea_global_decl_f2_28;
gea::CallableObject<double(double, double)> gea_global_decl_f2_314;
double gea_global_decl_f2_41;
gea::CallableObject<double(double, double)> gea_global_decl_f2_433;
gea::CallableObject<double(double)> gea_global_decl_f2_49;
gea::CallableObject<double(double, double, double, double, double, double)> gea_global_decl_f2_563;
gea::CallableObject<bool(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, double, double, double)> gea_global_decl_f2_736;
gea::CallableObject<bool(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, double, double, double)> gea_global_decl_f2_844;
gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, double, double, double, double, double)> gea_global_decl_f2_909;
gea::Ref<gea_class_decl_f20_49> gea_global_decl_f20_3200;
gea::Ref<gea_record_type_553> gea_global_decl_f20_3207;
gea::Ref<gea::TypedArray<uint8_t>> gea_global_decl_f20_4366;
long long gea_global_decl_f20_46;
gea::ConstructorObject<gea::Ref<gea_class_decl_f20_49>()> gea_global_decl_f20_49;
gea::CallableObject<std::string(double)> gea_global_decl_f3_1001;
long long gea_global_decl_f3_104;
long long gea_global_decl_f3_110;
gea::CallableObject<std::string(double)> gea_global_decl_f3_1123;
long long gea_global_decl_f3_116;
gea::CallableObject<std::string(double)> gea_global_decl_f3_1205;
long long gea_global_decl_f3_122;
long long gea_global_decl_f3_128;
gea::CallableObject<std::string(double)> gea_global_decl_f3_1289;
gea::ConstructorObject<gea::Ref<gea_class_decl_f3_1320>()> gea_global_decl_f3_1320;
long long gea_global_decl_f3_134;
long long gea_global_decl_f3_140;
long long gea_global_decl_f3_146;
long long gea_global_decl_f3_152;
long long gea_global_decl_f3_158;
long long gea_global_decl_f3_164;
long long gea_global_decl_f3_170;
long long gea_global_decl_f3_176;
long long gea_global_decl_f3_182;
long long gea_global_decl_f3_188;
long long gea_global_decl_f3_194;
long long gea_global_decl_f3_200;
long long gea_global_decl_f3_206;
long long gea_global_decl_f3_212;
long long gea_global_decl_f3_218;
long long gea_global_decl_f3_224;
long long gea_global_decl_f3_230;
long long gea_global_decl_f3_236;
long long gea_global_decl_f3_245;
long long gea_global_decl_f3_251;
long long gea_global_decl_f3_257;
long long gea_global_decl_f3_263;
long long gea_global_decl_f3_269;
long long gea_global_decl_f3_275;
double gea_global_decl_f3_281;
double gea_global_decl_f3_287;
double gea_global_decl_f3_293;
long long gea_global_decl_f3_299;
long long gea_global_decl_f3_305;
long long gea_global_decl_f3_311;
long long gea_global_decl_f3_317;
long long gea_global_decl_f3_323;
long long gea_global_decl_f3_329;
long long gea_global_decl_f3_335;
long long gea_global_decl_f3_341;
long long gea_global_decl_f3_347;
long long gea_global_decl_f3_353;
long long gea_global_decl_f3_359;
long long gea_global_decl_f3_365;
long long gea_global_decl_f3_371;
double gea_global_decl_f3_376;
long long gea_global_decl_f3_381;
double gea_global_decl_f3_386;
double gea_global_decl_f3_394;
double gea_global_decl_f3_403;
long long gea_global_decl_f3_408;
double gea_global_decl_f3_413;
double gea_global_decl_f3_421;
long long gea_global_decl_f3_430;
long long gea_global_decl_f3_436;
long long gea_global_decl_f3_441;
gea::CallableObject<double(double)> gea_global_decl_f3_447;
gea::CallableObject<double(double)> gea_global_decl_f3_471;
gea::CallableObject<double(double)> gea_global_decl_f3_502;
gea::CallableObject<double(double)> gea_global_decl_f3_526;
gea::CallableObject<double(double)> gea_global_decl_f3_557;
gea::CallableObject<double(double)> gea_global_decl_f3_579;
gea::CallableObject<double(double)> gea_global_decl_f3_607;
gea::CallableObject<double(double)> gea_global_decl_f3_629;
gea::CallableObject<double(double)> gea_global_decl_f3_671;
gea::CallableObject<std::string(double)> gea_global_decl_f3_689;
long long gea_global_decl_f3_74;
gea::CallableObject<std::string(double)> gea_global_decl_f3_797;
long long gea_global_decl_f3_80;
gea::CallableObject<std::string(double)> gea_global_decl_f3_849;
long long gea_global_decl_f3_86;
gea::CallableObject<std::string(double)> gea_global_decl_f3_887;
long long gea_global_decl_f3_92;
gea::CallableObject<std::string(double)> gea_global_decl_f3_925;
gea::CallableObject<std::string(double)> gea_global_decl_f3_963;
long long gea_global_decl_f3_98;
gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double)> gea_global_decl_f4_1003;
gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double)> gea_global_decl_f4_1212;
gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)> gea_global_decl_f4_1513;
gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)> gea_global_decl_f4_1617;
long long gea_global_decl_f4_18;
gea::CallableObject<double(double)> gea_global_decl_f4_187;
gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)> gea_global_decl_f4_224;
long long gea_global_decl_f4_24;
long long gea_global_decl_f4_30;
gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)> gea_global_decl_f4_318;
long long gea_global_decl_f4_36;
long long gea_global_decl_f4_42;
gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)> gea_global_decl_f4_424;
long long gea_global_decl_f4_48;
gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double)> gea_global_decl_f4_516;
long long gea_global_decl_f4_54;
long long gea_global_decl_f4_60;
long long gea_global_decl_f4_66;
long long gea_global_decl_f4_72;
gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)> gea_global_decl_f4_775;
long long gea_global_decl_f4_78;
long long gea_global_decl_f4_84;
long long gea_global_decl_f4_90;
gea::CallableObject<std::string(double)> gea_global_decl_f4_93;
gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, bool, gea::Ref<gea::TypedArray<double>>, double, double, bool, std::string, std::string, bool)> gea_global_decl_f6_39;
gea::CallableObject<bool(double, double, double, double, double)> gea_global_decl_f7_122;
gea::CallableObject<double(double)> gea_global_decl_f7_16;
gea::ConstructorObject<gea::Ref<gea_class_decl_f7_175>()> gea_global_decl_f7_175;
gea::CallableObject<double(double, double, double)> gea_global_decl_f7_40;
gea::CallableObject<bool(double, double, double, double, double, double)> gea_global_decl_f7_70;
gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, double, gea::Optional<double>)> gea_global_decl_f8_21;
gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, std::string, gea::Optional<double>, gea::Optional<bool>, gea::Optional<bool>, gea::Optional<double>)> gea_global_decl_f9_27;
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_63(const gea::Ref<gea_class_decl_f16_55>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_71(const gea::Ref<gea_class_decl_f16_55>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_79(const gea::Ref<gea_class_decl_f16_55>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_87(const gea::Ref<gea_class_decl_f16_55>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f16_95(const gea::Ref<gea_class_decl_f16_55>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f16_103(const gea::Ref<gea_class_decl_f16_55>& gea_this);
void gea_body_fn_decl_f16_235(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f16_254(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f16_276(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f16_295(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f16_317(const gea::Ref<gea_class_decl_f16_55>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7);
void gea_body_fn_decl_f16_409(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f16_436(const gea::Ref<gea_class_decl_f16_55>& gea_this, double gea_arg_0, double gea_arg_1);
[[maybe_unused]] void gea_body_region_node_f2_SourceFile_0_module_body();
double gea_body_fn_decl_f2_193(long long gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4);
double gea_body_fn_decl_f2_314(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f2_433(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f2_563(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5);
bool gea_body_fn_decl_f2_844(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5);
double gea_body_fn_decl_f2_909(gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13);
double gea_body_fn_decl_f2_909_stable_borrow(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1580(const gea::Ref<gea_class_decl_f2_1577>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1589(const gea::Ref<gea_class_decl_f2_1577>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1598(const gea::Ref<gea_class_decl_f2_1577>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1610(const gea::Ref<gea_class_decl_f2_1577>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1619(const gea::Ref<gea_class_decl_f2_1577>& gea_this);
void gea_body_fn_decl_f2_1642(const gea::Ref<gea_class_decl_f2_1577>& gea_this, double gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, gea::Ref<gea::TypedArray<double>> gea_arg_5, long long gea_arg_6, long long gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13, double gea_arg_14, double gea_arg_15, double gea_arg_16, double gea_arg_17, double gea_arg_18);
void gea_body_fn_decl_f2_1642_stable_borrow(const gea::Ref<gea_class_decl_f2_1577>& gea_this, double gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, const gea::Ref<gea::TypedArray<double>>& gea_arg_5, long long gea_arg_6, long long gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13, double gea_arg_14, double gea_arg_15, double gea_arg_16, double gea_arg_17, double gea_arg_18);
double gea_body_fn_decl_f19_1778(double gea_arg_0);
double gea_body_fn_decl_f19_1847(double gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f3_SourceFile_0_module_body();
double gea_body_fn_decl_f3_447(double gea_arg_0);
double gea_body_fn_decl_f3_471(long long gea_arg_0);
double gea_body_fn_decl_f3_502(double gea_arg_0);
double gea_body_fn_decl_f3_526(double gea_arg_0);
double gea_body_fn_decl_f3_557(double gea_arg_0);
double gea_body_fn_decl_f3_579(long long gea_arg_0);
double gea_body_fn_decl_f3_607(double gea_arg_0);
double gea_body_fn_decl_f3_629(double gea_arg_0);
double gea_body_fn_decl_f3_671(double gea_arg_0);
std::string gea_body_fn_decl_f3_1123(double gea_arg_0);
std::string gea_body_fn_decl_f3_1205(double gea_arg_0);
std::string gea_body_fn_decl_f3_1289(double gea_arg_0);
double gea_body_fn_decl_f3_1328(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_1345(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_1352(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_1359(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1508(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1516(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1524(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1532(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1540(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1553(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1577(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1588(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1599(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1610(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1621(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1714(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea_class_decl_f2_1577> gea_body_fn_decl_f3_1732(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea_class_decl_f16_55> gea_body_fn_decl_f3_1745(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
gea::Ref<gea_class_decl_f7_175> gea_body_fn_decl_f3_1753(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_1771(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_1805(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f3_1850(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_1861(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_1872(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_1883(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_1894(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_1954(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f3_1978(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_2477(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
void gea_body_fn_decl_f3_2832(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_2894(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
bool gea_body_fn_decl_f3_2907(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
bool gea_body_fn_decl_f3_2986(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_3075(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
void gea_body_fn_decl_f3_3352(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3380(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3413(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3469(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3511(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3553(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3595(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3693(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3710(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3735(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3840(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
void gea_body_fn_decl_f3_3957(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7);
long long gea_body_fn_decl_f3_4248(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f3_4287(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f3_4326(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f3_4365(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f3_4404(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f3_4444(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f3_4465(const gea::Ref<gea_class_decl_f3_1320>& gea_this, long long gea_arg_0);
long long gea_body_fn_decl_f3_4517(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f3_4538(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f3_4559(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f3_4580(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f3_4601(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f3_4664(const gea::Ref<gea_class_decl_f3_1320>& gea_this, long long gea_arg_0);
void gea_body_fn_decl_f3_4804(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1);
std::string gea_body_fn_decl_f3_5174(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
void gea_body_fn_decl_f3_5360(const gea::Ref<gea_class_decl_f3_1320>& gea_this, long long gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f3_6166(const gea::Ref<gea_class_decl_f3_1320>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9);
long long gea_body_fn_decl_f1_37(double gea_arg_0);
void gea_body_fn_decl_f1_129(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6);
double gea_body_fn_decl_f1_437(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9);
double gea_body_fn_decl_f1_798(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9);
double gea_body_fn_decl_f1_1042(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9);
double gea_body_fn_decl_f1_1179(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9);
long long gea_body_fn_decl_f4_187(double gea_arg_0);
void gea_body_fn_decl_f4_224(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f4_318(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f4_424(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f4_516(gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f4_775(gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, long long gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f4_1003(gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f4_1003_stable_borrow(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7);
long long gea_body_fn_decl_f4_1212(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f18_649(const gea::Ref<gea_class_decl_f18_646>& gea_this);
long long gea_body_fn_decl_f18_657(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f3_1320> gea_arg_2);
long long gea_body_fn_decl_f18_657_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, double gea_arg_1, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_2);
long long gea_body_fn_decl_f18_1223(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f3_1320> gea_arg_2);
long long gea_body_fn_decl_f18_1223_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, double gea_arg_1, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_2);
void gea_body_fn_decl_f18_1922(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f18_1922_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f18_2104(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f18_2104_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f18_2244(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, bool gea_arg_2);
void gea_body_fn_decl_f18_2244_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, bool gea_arg_2);
void gea_body_fn_decl_f18_2374(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, bool gea_arg_2);
void gea_body_fn_decl_f18_2374_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, bool gea_arg_2);
void gea_body_fn_decl_f18_2537(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f18_2537_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f18_2694(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, long long gea_arg_2, bool gea_arg_3);
void gea_body_fn_decl_f18_2694_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, long long gea_arg_2, bool gea_arg_3);
void gea_body_fn_decl_f18_2839(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f18_2839_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f18_2972(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f18_2972_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f18_3137(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f18_3137_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, long long gea_arg_1);
long long gea_body_fn_decl_f18_3808(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, gea::Ref<gea_class_decl_f3_1320> gea_arg_1);
long long gea_body_fn_decl_f18_3808_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_1);
void gea_body_fn_decl_f18_3889(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f18_3889_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1);
void gea_body_fn_decl_f18_4034(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f18_4034_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f18_6451(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f18_6451_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3);
void gea_body_fn_decl_f18_7229(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0);
void gea_body_fn_decl_f18_7229_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0);
void gea_body_fn_decl_f18_7525(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0);
void gea_body_fn_decl_f18_7525_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0);
void gea_body_fn_decl_f18_7590(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
void gea_body_fn_decl_f18_7590_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f11_143(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_151(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_159(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_167(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_175(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_183(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_191(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_199(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f11_207(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f11_215(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f11_223(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f11_231(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f11_239(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_252(const gea::Ref<gea_class_decl_f11_115>& gea_this);
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_260(const gea::Ref<gea_class_decl_f11_115>& gea_this);
void gea_body_fn_decl_f11_508(const gea::Ref<gea_class_decl_f11_115>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2);
void gea_body_fn_decl_f11_539(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4);
void gea_body_fn_decl_f11_616(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5);
void gea_body_fn_decl_f11_656(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6);
void gea_body_fn_decl_f11_699(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
void gea_body_fn_decl_f11_733(const gea::Ref<gea_class_decl_f11_115>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, double gea_arg_3, long long gea_arg_4);
void gea_body_fn_decl_f11_770(const gea::Ref<gea_class_decl_f11_115>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, long long gea_arg_6);
void gea_body_fn_decl_f11_813(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, long long gea_arg_5);
void gea_body_fn_decl_f11_853(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5, long long gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f11_989(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3);
void gea_body_fn_decl_f11_1029(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2);
void gea_body_fn_decl_f11_1066(const gea::Ref<gea_class_decl_f11_115>& gea_this, std::string gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f11_1066_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_this, const std::string& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f12_59(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, bool gea_arg_7, bool gea_arg_8, bool gea_arg_9, gea::Optional<bool> gea_arg_10, gea::Optional<bool> gea_arg_11);
void gea_body_fn_decl_f12_59_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, const std::string& gea_arg_5, const std::string& gea_arg_6, bool gea_arg_7, bool gea_arg_8, bool gea_arg_9, gea::Optional<bool> gea_arg_10, gea::Optional<bool> gea_arg_11);
void gea_body_fn_decl_f15_39(gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, bool gea_arg_6, bool gea_arg_7, bool gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11, gea::Optional<bool> gea_arg_12, gea::Optional<double> gea_arg_13);
void gea_body_fn_decl_f15_39_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, bool gea_arg_6, bool gea_arg_7, bool gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11, gea::Optional<bool> gea_arg_12, gea::Optional<double> gea_arg_13);
void gea_body_fn_decl_f15_282(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, bool gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<double> gea_arg_8);
void gea_body_fn_decl_f15_282_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, bool gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<double> gea_arg_8);
void gea_body_fn_decl_f13_37(gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, gea::Optional<bool> gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f13_37_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, gea::Optional<bool> gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f13_99(gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, long long gea_arg_2, double gea_arg_3, long long gea_arg_4, std::string gea_arg_5, bool gea_arg_6, bool gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<bool> gea_arg_11);
void gea_body_fn_decl_f13_99_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, double gea_arg_1, long long gea_arg_2, double gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, bool gea_arg_6, bool gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<bool> gea_arg_11);
void gea_body_fn_decl_f9_27(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<bool> gea_arg_9, gea::Optional<double> gea_arg_10);
void gea_body_fn_decl_f9_27_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, const std::string& gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<bool> gea_arg_9, gea::Optional<double> gea_arg_10);
void gea_body_fn_decl_f8_21(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f8_21_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, gea::Optional<double> gea_arg_6);
void gea_body_fn_decl_f6_39(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, gea::Ref<gea::TypedArray<double>> gea_arg_5, gea::Ref<gea::TypedArray<double>> gea_arg_6, long long gea_arg_7, bool gea_arg_8, gea::Ref<gea::TypedArray<double>> gea_arg_9, double gea_arg_10, double gea_arg_11, bool gea_arg_12, std::string gea_arg_13, std::string gea_arg_14, bool gea_arg_15);
void gea_body_fn_decl_f6_39_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const gea::Ref<gea::TypedArray<double>>& gea_arg_5, const gea::Ref<gea::TypedArray<double>>& gea_arg_6, long long gea_arg_7, bool gea_arg_8, const gea::Ref<gea::TypedArray<double>>& gea_arg_9, double gea_arg_10, double gea_arg_11, bool gea_arg_12, const std::string& gea_arg_13, const std::string& gea_arg_14, bool gea_arg_15);
void gea_body_fn_decl_f17_47(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7);
void gea_body_fn_decl_f17_47_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7);
std::string gea_body_fn_decl_f0_672(const gea::Ref<gea_class_decl_f0_669>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0);
std::string gea_body_fn_decl_f0_672_stable_borrow(const gea::Ref<gea_class_decl_f0_669>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0);
void gea_body_fn_decl_f0_1240(const gea::Ref<gea_class_decl_f0_669>& gea_this, gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2);
void gea_body_fn_decl_f0_1240_stable_borrow(const gea::Ref<gea_class_decl_f0_669>& gea_this, const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2);
void gea_body_fn_decl_f0_1404(const gea::Ref<gea_class_decl_f0_669>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, gea::Ref<gea_class_decl_f11_115> gea_arg_1);
void gea_body_fn_decl_f0_1404_stable_borrow(const gea::Ref<gea_class_decl_f0_669>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, const gea::Ref<gea_class_decl_f11_115>& gea_arg_1);
void gea_body_fn_decl_f0_2840(const gea::Ref<gea_class_decl_f0_669>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, gea::Ref<gea_class_decl_f11_115> gea_arg_1);
void gea_body_fn_decl_f0_2840_stable_borrow(const gea::Ref<gea_class_decl_f0_669>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, const gea::Ref<gea_class_decl_f11_115>& gea_arg_1);
gea::Ref<gea_class_decl_f18_646> gea_body_fn_decl_f20_74(const gea::Ref<gea_class_decl_f20_49>& gea_this);
gea::Ref<gea_class_decl_f0_669> gea_body_fn_decl_f20_81(const gea::Ref<gea_class_decl_f20_49>& gea_this);
void gea_body_fn_decl_f20_88(const gea::Ref<gea_class_decl_f20_49>& gea_this);
long long gea_body_fn_decl_f20_196(const gea::Ref<gea_class_decl_f20_49>& gea_this);
long long gea_body_fn_decl_f20_297(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_332(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f20_383(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f20_434(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_470(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_506(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
long long gea_body_fn_decl_f20_554(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f20_596(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2);
long long gea_body_fn_decl_f20_638(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8);
long long gea_body_fn_decl_f20_719(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_810(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10);
double gea_body_fn_decl_f20_896(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_948(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_977(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_1008(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_1039(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_1070(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_1102(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_1134(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_1165(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_1224(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_1283(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_1342(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_1401(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_1460(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_1519(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_1552(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_1581(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_1620(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_1676(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_1732(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_1788(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_1844(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_1900(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_1956(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_2012(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_2068(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_2124(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_2180(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_2236(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_2265(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_2321(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2350(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_2406(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_2462(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_2499(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2528(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2557(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2586(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2615(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2644(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2673(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2702(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2731(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2761(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_2791(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_2822(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_2878(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_2915(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_2952(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_2989(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_3026(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3063(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3100(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1);
long long gea_body_fn_decl_f20_3138(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_3153(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f20_3168(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_3183(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f20_SourceFile_0_module_body();
double gea_body_fn_decl_f20_3212();
double gea_body_fn_decl_f20_3221(double gea_arg_0);
double gea_body_fn_decl_f20_3234(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3251(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f20_3276(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f20_3301(double gea_arg_0);
double gea_body_fn_decl_f20_3314(double gea_arg_0);
double gea_body_fn_decl_f20_3327(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3);
double gea_body_fn_decl_f20_3352(double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f20_3373(double gea_arg_0, double gea_arg_1, double gea_arg_2);
double gea_body_fn_decl_f20_3394(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8);
double gea_body_fn_decl_f20_3439(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3456(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10);
double gea_body_fn_decl_f20_3509(double gea_arg_0);
double gea_body_fn_decl_f20_3522(double gea_arg_0);
double gea_body_fn_decl_f20_3535(double gea_arg_0);
double gea_body_fn_decl_f20_3548(double gea_arg_0);
double gea_body_fn_decl_f20_3561(double gea_arg_0);
double gea_body_fn_decl_f20_3574(double gea_arg_0);
double gea_body_fn_decl_f20_3587(double gea_arg_0);
double gea_body_fn_decl_f20_3600(double gea_arg_0);
double gea_body_fn_decl_f20_3613(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3630(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3647(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3664(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3681(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3698(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3715(double gea_arg_0);
double gea_body_fn_decl_f20_3728(double gea_arg_0);
double gea_body_fn_decl_f20_3741(double gea_arg_0);
double gea_body_fn_decl_f20_3754(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3771(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3788(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3805(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3822(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3839(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3856(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3873(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3890(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3907(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3924(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3941(double gea_arg_0);
double gea_body_fn_decl_f20_3954(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_3971(double gea_arg_0);
double gea_body_fn_decl_f20_3984(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4001(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4018(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4035(double gea_arg_0);
double gea_body_fn_decl_f20_4048(double gea_arg_0);
double gea_body_fn_decl_f20_4061(double gea_arg_0);
double gea_body_fn_decl_f20_4074(double gea_arg_0);
double gea_body_fn_decl_f20_4087(double gea_arg_0);
double gea_body_fn_decl_f20_4100(double gea_arg_0);
double gea_body_fn_decl_f20_4113(double gea_arg_0);
double gea_body_fn_decl_f20_4126(double gea_arg_0);
double gea_body_fn_decl_f20_4139(double gea_arg_0);
double gea_body_fn_decl_f20_4152(double gea_arg_0);
double gea_body_fn_decl_f20_4165(double gea_arg_0);
double gea_body_fn_decl_f20_4178(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4195(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4212(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4229(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4246(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4263(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4280(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4297(double gea_arg_0, double gea_arg_1);
double gea_body_fn_decl_f20_4314(double gea_arg_0);
double gea_body_fn_decl_f20_4327(double gea_arg_0);
double gea_body_fn_decl_f20_4340(double gea_arg_0);
double gea_body_fn_decl_f20_4353(double gea_arg_0);
void gea_body_fn_decl_f7_208(const gea::Ref<gea_class_decl_f7_175>& gea_this, long long gea_arg_0, long long gea_arg_1);
void gea_body_fn_decl_f7_261(const gea::Ref<gea_class_decl_f7_175>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3);
void gea_body_fn_decl_f7_427(const gea::Ref<gea_class_decl_f7_175>& gea_this);
long long gea_body_fn_decl_f7_474(const gea::Ref<gea_class_decl_f7_175>& gea_this);
long long gea_body_fn_decl_f7_498(const gea::Ref<gea_class_decl_f7_175>& gea_this);
void gea_body_fn_decl_f16_111(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5);
void gea_body_fn_decl_f16_223(const gea::Ref<gea_class_decl_f16_55>& gea_this);
bool gea_body_fn_decl_f2_736(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5);
double gea_body_fn_decl_f3_1784(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_2369(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
bool gea_body_fn_decl_f3_2758(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
bool gea_body_fn_decl_f3_2770(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_2782(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_2791(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
void gea_body_fn_decl_f3_3054(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f3_3831(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_3921(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_3938(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_4731(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f1_72(const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_0, double gea_arg_1, double gea_arg_2);
void gea_body_fn_decl_f4_1513(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, long long gea_arg_6);
void gea_body_fn_decl_f4_1617(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, long long gea_arg_6);
void gea_body_fn_decl_f11_273(const gea::Ref<gea_class_decl_f11_115>& gea_this);
void gea_body_fn_decl_f11_320(const gea::Ref<gea_class_decl_f11_115>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, long long gea_arg_7, double gea_arg_8, long long gea_arg_9, double gea_arg_10, long long gea_arg_11);
double gea_body_fn_decl_f11_920(const gea::Ref<gea_class_decl_f11_115>& gea_this);
void gea_body_fn_decl_f11_929(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1);
[[maybe_unused]] void gea_body_region_node_f12_SourceFile_0_module_body();
gea::Ref<gea_class_decl_f3_1320> gea_body_fn_decl_f20_118(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
gea::Ref<gea_class_decl_f11_115> gea_body_fn_decl_f20_157(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
long long gea_body_fn_decl_f20_248(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0);
double gea_body_fn_decl_f7_16(double gea_arg_0);
double gea_body_fn_decl_f7_40(double gea_arg_0, double gea_arg_1, double gea_arg_2);
bool gea_body_fn_decl_f7_70(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, long long gea_arg_5);
bool gea_body_fn_decl_f7_122(double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4);
[[maybe_unused]] void gea_body_region_node_f16_SourceFile_0_module_body();
double gea_body_fn_decl_f2_49(double gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f19_SourceFile_0_module_body();
long long gea_body_fn_decl_f19_1656(long long gea_arg_0);
long long gea_body_fn_decl_f19_1708(long long gea_arg_0);
long long gea_body_fn_decl_f19_1760(long long gea_arg_0);
long long gea_body_fn_decl_f19_1816(long long gea_arg_0);
std::string gea_body_fn_decl_f3_689(double gea_arg_0);
std::string gea_body_fn_decl_f3_797(long long gea_arg_0);
std::string gea_body_fn_decl_f3_849(double gea_arg_0);
std::string gea_body_fn_decl_f3_887(long long gea_arg_0);
std::string gea_body_fn_decl_f3_925(double gea_arg_0);
std::string gea_body_fn_decl_f3_963(long long gea_arg_0);
std::string gea_body_fn_decl_f3_1001(double gea_arg_0);
long long gea_body_fn_decl_f3_1905(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1);
std::string gea_body_fn_decl_f3_5301(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f10_SourceFile_0_module_body();
bool gea_body_fn_decl_f10_31(double gea_arg_0, long long gea_arg_1);
double gea_body_fn_decl_f10_51(double gea_arg_0, long long gea_arg_1, bool gea_arg_2);
[[maybe_unused]] void gea_body_region_node_f1_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f4_SourceFile_0_module_body();
std::string gea_body_fn_decl_f4_93(long long gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f18_SourceFile_0_module_body();
long long gea_body_fn_decl_f18_588(double gea_arg_0);
[[maybe_unused]] void gea_body_region_node_f11_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f14_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f7_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f15_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f13_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f9_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f8_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f6_SourceFile_0_module_body();
[[maybe_unused]] void gea_body_region_node_f17_SourceFile_0_module_body();
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f3_1320>>> gea_body_fn_decl_f20_52(const gea::Ref<gea_class_decl_f20_49>& gea_this);
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f11_115>>> gea_body_fn_decl_f20_63(const gea::Ref<gea_class_decl_f20_49>& gea_this);
[[maybe_unused]] void gea_body_region_node_f0_SourceFile_0_module_body();
long long gea_body_fn_decl_f2_1631(const gea::Ref<gea_class_decl_f2_1577>& gea_this);
long long gea_body_fn_decl_f19_1926();
long long gea_body_fn_decl_f3_1451(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1482(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1566(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1647(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1683(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f7_178(const gea::Ref<gea_class_decl_f7_175>& gea_this);
long long gea_body_fn_decl_f7_183(const gea::Ref<gea_class_decl_f7_175>& gea_this);
long long gea_body_fn_decl_f7_188(const gea::Ref<gea_class_decl_f7_175>& gea_this);
long long gea_body_fn_decl_f7_193(const gea::Ref<gea_class_decl_f7_175>& gea_this);
long long gea_body_fn_decl_f7_198(const gea::Ref<gea_class_decl_f7_175>& gea_this);
long long gea_body_fn_decl_f7_203(const gea::Ref<gea_class_decl_f7_175>& gea_this);
long long gea_body_fn_decl_f16_58(const gea::Ref<gea_class_decl_f16_55>& gea_this);
long long gea_body_fn_decl_f2_1637(const gea::Ref<gea_class_decl_f2_1577>& gea_this);
long long gea_body_fn_decl_f3_1323(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1335(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1340(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1366(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1371(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1376(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1381(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1386(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1391(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1396(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1401(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1406(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1411(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1416(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1421(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1426(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1431(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1436(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1441(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1446(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1457(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1462(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1467(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1472(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1477(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1488(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1493(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1498(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1503(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1548(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1561(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1572(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1632(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1637(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1642(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1653(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1658(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1663(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1668(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1673(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1678(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1689(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1694(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
double gea_body_fn_decl_f3_1699(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1704(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1709(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1722(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1727(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1740(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1761(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f3_1766(const gea::Ref<gea_class_decl_f3_1320>& gea_this);
long long gea_body_fn_decl_f11_118(const gea::Ref<gea_class_decl_f11_115>& gea_this);
long long gea_body_fn_decl_f11_123(const gea::Ref<gea_class_decl_f11_115>& gea_this);
long long gea_body_fn_decl_f11_128(const gea::Ref<gea_class_decl_f11_115>& gea_this);
long long gea_body_fn_decl_f11_133(const gea::Ref<gea_class_decl_f11_115>& gea_this);
long long gea_body_fn_decl_f11_138(const gea::Ref<gea_class_decl_f11_115>& gea_this);
long long gea_body_fn_decl_f11_247(const gea::Ref<gea_class_decl_f11_115>& gea_this);
long long gea_body_fn_decl_f11_268(const gea::Ref<gea_class_decl_f11_115>& gea_this);
bool gea_class_decl_f20_49::gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
}
bool gea_class_decl_f20_49::gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
}
void gea_class_decl_f20_49::gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
}
void gea_class_decl_f20_49::gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
}
bool gea_class_decl_f20_49::gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
}
bool gea_class_decl_f20_49::gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
}
void gea_class_decl_f20_49::gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    if (gea_present_states) gea_declared.push_back(gea::PropertyKey::string("states"));
    if (gea_present_buffers) gea_declared.push_back(gea::PropertyKey::string("buffers"));
    if (gea_present_controller) gea_declared.push_back(gea::PropertyKey::string("controller"));
    if (gea_present_renderer) gea_declared.push_back(gea::PropertyKey::string("renderer"));
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
}
bool gea_class_decl_f20_49::gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    if (gea_present_states && gea_attributes_states.enumerable) gea_out.push_back("states");
    if (gea_present_buffers && gea_attributes_buffers.enumerable) gea_out.push_back("buffers");
    if (gea_present_controller && gea_attributes_controller.enumerable) gea_out.push_back("controller");
    if (gea_present_renderer && gea_attributes_renderer.enumerable) gea_out.push_back("renderer");
    return true;
}
bool gea_class_decl_f3_1320::gea_ownFieldPresent(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldPresent(*this, gea_name, gea_out)) return true;
    return false;
}
bool gea_class_decl_f3_1320::gea_ownFieldEnumerable(const gea::PropertyKey& gea_key, bool& gea_out) const {
    if (gea_key.isSymbol()) return false;
    const std::string_view gea_name = gea_key.text();
    if (gea::detail::nativeOwnFieldEnumerable(*this, gea_name, gea_out)) return true;
    return false;
}
void gea_class_decl_f3_1320::gea_freezeOwnFields() {
    gea::detail::nativeFreezeOwnFields(*this);
}
void gea_class_decl_f3_1320::gea_sealOwnFields() {
    gea::detail::nativeSealOwnFields(*this);
}
bool gea_class_decl_f3_1320::gea_ownFieldsFrozen() const {
    if (!gea::detail::nativeOwnFieldsFrozen(*this)) return false;
    return true;
}
bool gea_class_decl_f3_1320::gea_ownFieldsSealed() const {
    if (!gea::detail::nativeOwnFieldsSealed(*this)) return false;
    return true;
}
void gea_class_decl_f3_1320::gea_ownFieldKeys(std::vector<gea::PropertyKey>& gea_out) const {
    const std::size_t gea_start = gea_out.size();
    std::vector<gea::PropertyKey>& gea_declared = gea_out;
    gea::detail::appendNativeStringFieldKeys(*this, gea_stringFieldMetadata, gea_declared);
    gea::detail::orderOwnPropertyKeysFrom(gea_out, gea_start);
}
bool gea_class_decl_f3_1320::gea_ownEnumerableStringKeys(std::vector<std::string>& gea_out) const {
    gea::detail::appendNativeEnumerableStringFieldKeys(*this, gea_stringFieldMetadata, gea_out);
    return true;
}
inline constexpr char gea_decl_tag_fn_decl_f16_63 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_71 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_79 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_87 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_95 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_103 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_235 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_254 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_276 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_295 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_317 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_409 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_436 = 0;
inline constexpr char gea_decl_tag_region_node_f2_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_193 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_314 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_433 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_563 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_844 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_909 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1580 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1589 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1598 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1610 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1619 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1642 = 0;
inline constexpr char gea_decl_tag_fn_decl_f19_1778 = 0;
inline constexpr char gea_decl_tag_fn_decl_f19_1847 = 0;
inline constexpr char gea_decl_tag_region_node_f3_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_447 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_471 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_502 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_526 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_557 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_579 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_607 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_629 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_671 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1123 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1205 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1289 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1328 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1345 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1352 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1359 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1508 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1516 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1524 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1532 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1540 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1553 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1577 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1588 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1599 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1610 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1621 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1714 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1732 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1745 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1753 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1771 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1805 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1850 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1861 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1872 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1883 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1894 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1954 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1978 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2477 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2832 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2894 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2907 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2986 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3075 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3352 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3380 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3413 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3469 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3511 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3553 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3595 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3693 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3710 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3735 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3840 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3957 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4248 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4287 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4326 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4365 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4404 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4444 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4465 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4517 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4538 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4559 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4580 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4601 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4664 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4804 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_5174 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_5360 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_6166 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_37 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_129 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_437 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_798 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1042 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_1179 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_187 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_224 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_318 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_424 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_516 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_775 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_1003 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_1212 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_649 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_657 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_1223 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_1922 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_2104 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_2244 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_2374 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_2537 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_2694 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_2839 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_2972 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_3137 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_3808 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_3889 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_4034 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_6451 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_7229 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_7525 = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_7590 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_143 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_151 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_159 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_167 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_175 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_183 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_191 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_199 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_207 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_215 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_223 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_231 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_239 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_252 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_260 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_508 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_539 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_616 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_656 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_699 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_733 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_770 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_813 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_853 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_989 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_1029 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_1066 = 0;
inline constexpr char gea_decl_tag_fn_decl_f12_59 = 0;
inline constexpr char gea_decl_tag_fn_decl_f15_39 = 0;
inline constexpr char gea_decl_tag_fn_decl_f15_282 = 0;
inline constexpr char gea_decl_tag_fn_decl_f13_37 = 0;
inline constexpr char gea_decl_tag_fn_decl_f13_99 = 0;
inline constexpr char gea_decl_tag_fn_decl_f9_27 = 0;
inline constexpr char gea_decl_tag_fn_decl_f8_21 = 0;
inline constexpr char gea_decl_tag_fn_decl_f6_39 = 0;
inline constexpr char gea_decl_tag_fn_decl_f17_47 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_672 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_1240 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_1404 = 0;
inline constexpr char gea_decl_tag_fn_decl_f0_2840 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_74 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_81 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_88 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_196 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_297 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_332 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_383 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_434 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_470 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_506 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_554 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_596 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_638 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_719 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_810 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_896 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_948 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_977 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1008 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1039 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1070 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1102 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1134 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1165 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1224 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1283 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1342 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1401 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1460 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1519 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1552 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1581 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1620 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1676 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1732 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1788 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1844 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1900 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_1956 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2012 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2068 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2124 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2180 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2236 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2265 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2321 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2350 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2406 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2462 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2499 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2528 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2557 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2586 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2615 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2644 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2673 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2702 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2731 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2761 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2791 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2822 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2878 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2915 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2952 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_2989 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3026 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3063 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3100 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3138 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3153 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3168 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3183 = 0;
inline constexpr char gea_decl_tag_region_node_f20_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3212 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3221 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3234 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3251 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3276 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3301 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3314 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3327 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3352 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3373 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3394 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3439 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3456 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3509 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3522 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3535 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3548 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3561 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3574 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3587 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3600 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3613 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3630 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3647 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3664 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3681 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3698 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3715 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3728 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3741 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3754 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3771 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3788 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3805 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3822 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3839 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3856 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3873 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3890 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3907 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3924 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3941 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3954 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3971 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_3984 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4001 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4018 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4035 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4048 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4061 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4074 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4087 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4100 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4113 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4126 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4139 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4152 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4165 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4178 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4195 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4212 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4229 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4246 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4263 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4280 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4297 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4314 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4327 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4340 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_4353 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_208 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_261 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_427 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_474 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_498 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_111 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_223 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_736 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1784 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2369 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2758 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2770 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2782 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_2791 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3054 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3831 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3921 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_3938 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_4731 = 0;
inline constexpr char gea_decl_tag_fn_decl_f1_72 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_1513 = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_1617 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_273 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_320 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_920 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_929 = 0;
inline constexpr char gea_decl_tag_region_node_f12_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_118 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_157 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_248 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_16 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_40 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_70 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_122 = 0;
inline constexpr char gea_decl_tag_region_node_f16_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_49 = 0;
inline constexpr char gea_decl_tag_region_node_f19_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f19_1656 = 0;
inline constexpr char gea_decl_tag_fn_decl_f19_1708 = 0;
inline constexpr char gea_decl_tag_fn_decl_f19_1760 = 0;
inline constexpr char gea_decl_tag_fn_decl_f19_1816 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_689 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_797 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_849 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_887 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_925 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_963 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1001 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1905 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_5301 = 0;
inline constexpr char gea_decl_tag_region_node_f10_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_31 = 0;
inline constexpr char gea_decl_tag_fn_decl_f10_51 = 0;
inline constexpr char gea_decl_tag_region_node_f1_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f4_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f4_93 = 0;
inline constexpr char gea_decl_tag_region_node_f18_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f18_588 = 0;
inline constexpr char gea_decl_tag_region_node_f11_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f14_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f7_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f15_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f13_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f9_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f8_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f6_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_region_node_f17_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_52 = 0;
inline constexpr char gea_decl_tag_fn_decl_f20_63 = 0;
inline constexpr char gea_decl_tag_region_node_f0_SourceFile_0_module_body = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1631 = 0;
inline constexpr char gea_decl_tag_fn_decl_f19_1926 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1451 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1482 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1566 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1647 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1683 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_178 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_183 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_188 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_193 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_198 = 0;
inline constexpr char gea_decl_tag_fn_decl_f7_203 = 0;
inline constexpr char gea_decl_tag_fn_decl_f16_58 = 0;
inline constexpr char gea_decl_tag_fn_decl_f2_1637 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1323 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1335 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1340 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1366 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1371 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1376 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1381 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1386 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1391 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1396 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1401 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1406 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1411 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1416 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1421 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1426 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1431 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1436 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1441 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1446 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1457 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1462 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1467 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1472 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1477 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1488 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1493 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1498 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1503 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1548 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1561 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1572 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1632 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1637 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1642 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1653 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1658 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1663 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1668 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1673 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1678 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1689 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1694 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1699 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1704 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1709 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1722 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1727 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1740 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1761 = 0;
inline constexpr char gea_decl_tag_fn_decl_f3_1766 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_118 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_123 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_128 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_133 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_138 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_247 = 0;
inline constexpr char gea_decl_tag_fn_decl_f11_268 = 0;
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_63_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this) { return gea_body_fn_decl_f16_63(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_71_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this) { return gea_body_fn_decl_f16_71(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_79_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this) { return gea_body_fn_decl_f16_79(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_87_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this) { return gea_body_fn_decl_f16_87(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f16_95_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this) { return gea_body_fn_decl_f16_95(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f16_103_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this) { return gea_body_fn_decl_f16_103(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f16_235_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this, double gea_arg_0) { gea_body_fn_decl_f16_235(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f16_254_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f16_254(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f16_276_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this, double gea_arg_0) { gea_body_fn_decl_f16_276(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f16_295_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f16_295(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f16_317_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f16_317(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f16_409_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this, double gea_arg_0) { gea_body_fn_decl_f16_409(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f16_436_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f16_436(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_193_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { return gea_body_fn_decl_f2_193(static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_314_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f2_314(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_433_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f2_433(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_563_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { return gea_body_fn_decl_f2_563(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5)); }
[[maybe_unused]] static bool gea_body_fn_decl_f2_844_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { return gea_body_fn_decl_f2_844(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_909_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13) { return gea_body_fn_decl_f2_909_stable_borrow(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9), std::forward<double>(gea_arg_10), std::forward<double>(gea_arg_11), std::forward<double>(gea_arg_12), std::forward<double>(gea_arg_13)); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1580_thunk(void*, gea::Ref<gea_class_decl_f2_1577> gea_this) { return gea_body_fn_decl_f2_1580(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1589_thunk(void*, gea::Ref<gea_class_decl_f2_1577> gea_this) { return gea_body_fn_decl_f2_1589(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1598_thunk(void*, gea::Ref<gea_class_decl_f2_1577> gea_this) { return gea_body_fn_decl_f2_1598(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1610_thunk(void*, gea::Ref<gea_class_decl_f2_1577> gea_this) { return gea_body_fn_decl_f2_1610(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1619_thunk(void*, gea::Ref<gea_class_decl_f2_1577> gea_this) { return gea_body_fn_decl_f2_1619(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f2_1642_thunk(void*, gea::Ref<gea_class_decl_f2_1577> gea_this, double gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, gea::Ref<gea::TypedArray<double>> gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13, double gea_arg_14, double gea_arg_15, double gea_arg_16, double gea_arg_17, double gea_arg_18) { gea_body_fn_decl_f2_1642_stable_borrow(gea_this, std::forward<double>(gea_arg_0), gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, gea_arg_5, static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9), std::forward<double>(gea_arg_10), std::forward<double>(gea_arg_11), std::forward<double>(gea_arg_12), std::forward<double>(gea_arg_13), std::forward<double>(gea_arg_14), std::forward<double>(gea_arg_15), std::forward<double>(gea_arg_16), std::forward<double>(gea_arg_17), std::forward<double>(gea_arg_18)); }
[[maybe_unused]] static double gea_body_fn_decl_f19_1778_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f19_1778(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f19_1847_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f19_1847(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_447_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_447(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_471_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_471(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_502_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_502(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_526_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_526(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_557_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_557(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_579_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_579(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_607_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_607(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_629_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_629(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_671_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_671(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_1123_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_1123(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_1205_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_1205(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_1289_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_1289(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1328_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1328(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1345_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1345(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1352_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1352(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1359_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1359(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1508_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1508(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1516_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1516(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1524_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1524(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1532_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1532(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1540_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1540(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1553_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1553(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1577_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1577(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1588_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1588(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1599_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1599(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1610_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1610(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1621_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1621(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1714_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1714(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f2_1577> gea_body_fn_decl_f3_1732_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1732(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f16_55> gea_body_fn_decl_f3_1745_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1745(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f7_175> gea_body_fn_decl_f3_1753_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1753(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_1771_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_1771(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_1805_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { gea_body_fn_decl_f3_1805(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1850_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1850(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1861_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1861(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1872_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1872(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1883_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1883(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1894_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1894(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1954_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f3_1954(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_1978_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_1978(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_2477_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { gea_body_fn_decl_f3_2477(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_2832_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_2832(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_2894_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_2894(gea_this); }
[[maybe_unused]] static bool gea_body_fn_decl_f3_2907_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_2907(gea_this); }
[[maybe_unused]] static bool gea_body_fn_decl_f3_2986_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_2986(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_3075_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return gea_body_fn_decl_f3_3075(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3352_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3352(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3380_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3380(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3413_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3413(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3469_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3469(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3511_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3511(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3553_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3553(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3595_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3595(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3693_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3693(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3710_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3710(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3735_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { gea_body_fn_decl_f3_3735(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3840_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { gea_body_fn_decl_f3_3840(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3957_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f3_3957(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4248_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f3_4248(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4287_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f3_4287(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4326_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f3_4326(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4365_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f3_4365(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4404_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f3_4404(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4444_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f3_4444(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4465_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f3_4465(gea_this, static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4517_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f3_4517(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4538_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f3_4538(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4559_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return gea_body_fn_decl_f3_4559(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4580_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return gea_body_fn_decl_f3_4580(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4601_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f3_4601(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4664_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return gea_body_fn_decl_f3_4664(gea_this, static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_4804_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f3_4804(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_5174_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return gea_body_fn_decl_f3_5174(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_5360_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f3_5360(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f3_6166_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9) { gea_body_fn_decl_f3_6166(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_37_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f1_37(std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static void gea_body_fn_decl_f1_129_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f1_129(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_437_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Ref<gea::TypedArray<int32_t>> gea_arg_9) { return gea_body_fn_decl_f1_437(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_798_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Ref<gea::TypedArray<int32_t>> gea_arg_9) { return gea_body_fn_decl_f1_798(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), static_cast<long long>(gea_arg_8), std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_1042_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Ref<gea::TypedArray<int32_t>> gea_arg_9) { return gea_body_fn_decl_f1_1042(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), static_cast<long long>(gea_arg_8), std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_1179_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, gea::Ref<gea::TypedArray<int32_t>> gea_arg_9) { return gea_body_fn_decl_f1_1179(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), static_cast<long long>(gea_arg_8), std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_9)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_187_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f4_187(std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static void gea_body_fn_decl_f4_224_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f4_224(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_318_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f4_318(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_424_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f4_424(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_516_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f4_516(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_775_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f4_775(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_1003_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f4_1003_stable_borrow(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7)); }
[[maybe_unused]] static double gea_body_fn_decl_f4_1212_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { return static_cast<double>(gea_body_fn_decl_f4_1212(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7))); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f18_649_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this) { return gea_body_fn_decl_f18_649(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f18_657_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f3_1320> gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f18_657_stable_borrow(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f18_1223_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f3_1320> gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f18_1223_stable_borrow(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_1922_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_2104_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_2244_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, bool gea_arg_2) { gea_body_fn_decl_f18_2244_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<bool>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_2374_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, bool gea_arg_2) { gea_body_fn_decl_f18_2374_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<bool>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_2537_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f18_2537_stable_borrow(gea_this, gea_arg_0, static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_2694_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, bool gea_arg_3) { gea_body_fn_decl_f18_2694_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), std::forward<bool>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_2839_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f18_2839_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_2972_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f18_2972_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_3137_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f18_3137_stable_borrow(gea_this, gea_arg_0, static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f18_3808_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, double gea_arg_0, gea::Ref<gea_class_decl_f3_1320> gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f18_3808_stable_borrow(gea_this, std::forward<double>(gea_arg_0), gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_3889_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f18_3889_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_4034_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) { gea_body_fn_decl_f18_4034_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<gea::Optional<double>>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_6451_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) { gea_body_fn_decl_f18_6451_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<gea::Optional<double>>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f18_7229_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0) { gea_body_fn_decl_f18_7229_stable_borrow(gea_this, gea_arg_0); }
[[maybe_unused]] static void gea_body_fn_decl_f18_7525_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0) { gea_body_fn_decl_f18_7525_stable_borrow(gea_this, gea_arg_0); }
[[maybe_unused]] static void gea_body_fn_decl_f18_7590_thunk(void*, gea::Ref<gea_class_decl_f18_646> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f18_7590_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f11_143_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_143(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_151_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_151(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_159_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_159(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_167_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_167(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_175_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_175(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_183_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_183(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_191_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_191(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_199_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_199(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f11_207_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_207(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f11_215_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_215(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f11_223_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_223(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f11_231_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_231(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f11_239_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_239(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_252_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_252(gea_this); }
[[maybe_unused]] static gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_260_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_260(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f11_508_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f11_508(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_539_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f11_539(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_616_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f11_616(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_656_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f11_656(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_699_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f11_699(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_733_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { gea_body_fn_decl_f11_733(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_770_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f11_770(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), static_cast<long long>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_813_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f11_813(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_853_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f11_853(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_989_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f11_989(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_1029_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f11_1029(gea_this, std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_1066_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, std::string gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6) { gea_body_fn_decl_f11_1066_stable_borrow(gea_this, gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<gea::Optional<double>>(gea_arg_5), std::forward<gea::Optional<double>>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f12_59_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, bool gea_arg_7, bool gea_arg_8, bool gea_arg_9, gea::Optional<bool> gea_arg_10, gea::Optional<bool> gea_arg_11) { gea_body_fn_decl_f12_59_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), gea_arg_5, gea_arg_6, std::forward<bool>(gea_arg_7), std::forward<bool>(gea_arg_8), std::forward<bool>(gea_arg_9), std::forward<gea::Optional<bool>>(gea_arg_10), std::forward<gea::Optional<bool>>(gea_arg_11)); }
[[maybe_unused]] static void gea_body_fn_decl_f15_39_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, std::string gea_arg_5, bool gea_arg_6, bool gea_arg_7, bool gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11, gea::Optional<bool> gea_arg_12, gea::Optional<double> gea_arg_13) { gea_body_fn_decl_f15_39_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), gea_arg_5, std::forward<bool>(gea_arg_6), std::forward<bool>(gea_arg_7), std::forward<bool>(gea_arg_8), std::forward<gea::Optional<double>>(gea_arg_9), std::forward<gea::Optional<double>>(gea_arg_10), std::forward<gea::Optional<double>>(gea_arg_11), std::forward<gea::Optional<bool>>(gea_arg_12), std::forward<gea::Optional<double>>(gea_arg_13)); }
[[maybe_unused]] static void gea_body_fn_decl_f15_282_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, std::string gea_arg_5, bool gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<double> gea_arg_8) { gea_body_fn_decl_f15_282_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), gea_arg_5, std::forward<bool>(gea_arg_6), std::forward<gea::Optional<double>>(gea_arg_7), std::forward<gea::Optional<double>>(gea_arg_8)); }
[[maybe_unused]] static void gea_body_fn_decl_f13_37_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<bool> gea_arg_5, gea::Optional<double> gea_arg_6) { gea_body_fn_decl_f13_37_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), std::forward<gea::Optional<bool>>(gea_arg_5), std::forward<gea::Optional<double>>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f13_99_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, std::string gea_arg_5, bool gea_arg_6, bool gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<bool> gea_arg_11) { gea_body_fn_decl_f13_99_stable_borrow(gea_arg_0, std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), std::forward<double>(gea_arg_3), static_cast<long long>(gea_arg_4), gea_arg_5, std::forward<bool>(gea_arg_6), std::forward<bool>(gea_arg_7), std::forward<gea::Optional<bool>>(gea_arg_8), std::forward<gea::Optional<double>>(gea_arg_9), std::forward<gea::Optional<double>>(gea_arg_10), std::forward<gea::Optional<bool>>(gea_arg_11)); }
[[maybe_unused]] static void gea_body_fn_decl_f9_27_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<bool> gea_arg_9, gea::Optional<double> gea_arg_10) { gea_body_fn_decl_f9_27_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), gea_arg_5, gea_arg_6, std::forward<gea::Optional<double>>(gea_arg_7), std::forward<gea::Optional<bool>>(gea_arg_8), std::forward<gea::Optional<bool>>(gea_arg_9), std::forward<gea::Optional<double>>(gea_arg_10)); }
[[maybe_unused]] static void gea_body_fn_decl_f8_21_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, gea::Optional<double> gea_arg_6) { gea_body_fn_decl_f8_21_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<gea::Optional<double>>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f6_39_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Ref<gea::TypedArray<double>> gea_arg_5, gea::Ref<gea::TypedArray<double>> gea_arg_6, double gea_arg_7, bool gea_arg_8, gea::Ref<gea::TypedArray<double>> gea_arg_9, double gea_arg_10, double gea_arg_11, bool gea_arg_12, std::string gea_arg_13, std::string gea_arg_14, bool gea_arg_15) { gea_body_fn_decl_f6_39_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), gea_arg_5, gea_arg_6, static_cast<long long>(gea_arg_7), std::forward<bool>(gea_arg_8), gea_arg_9, std::forward<double>(gea_arg_10), std::forward<double>(gea_arg_11), std::forward<bool>(gea_arg_12), gea_arg_13, gea_arg_14, std::forward<bool>(gea_arg_15)); }
[[maybe_unused]] static void gea_body_fn_decl_f17_47_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7) { gea_body_fn_decl_f17_47_stable_borrow(gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6), static_cast<long long>(gea_arg_7)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f0_672_thunk(void*, gea::Ref<gea_class_decl_f0_669> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0) { return gea_body_fn_decl_f0_672_stable_borrow(gea_this, gea_arg_0); }
[[maybe_unused]] static void gea_body_fn_decl_f0_1240_thunk(void*, gea::Ref<gea_class_decl_f0_669> gea_this, gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2) { gea_body_fn_decl_f0_1240_stable_borrow(gea_this, gea_arg_0, static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f0_1404_thunk(void*, gea::Ref<gea_class_decl_f0_669> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, gea::Ref<gea_class_decl_f11_115> gea_arg_1) { gea_body_fn_decl_f0_1404_stable_borrow(gea_this, gea_arg_0, gea_arg_1); }
[[maybe_unused]] static void gea_body_fn_decl_f0_2840_thunk(void*, gea::Ref<gea_class_decl_f0_669> gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, gea::Ref<gea_class_decl_f11_115> gea_arg_1) { gea_body_fn_decl_f0_2840_stable_borrow(gea_this, gea_arg_0, gea_arg_1); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f18_646> gea_body_fn_decl_f20_74_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this) { return gea_body_fn_decl_f20_74(gea_this); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f0_669> gea_body_fn_decl_f20_81_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this) { return gea_body_fn_decl_f20_81(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f20_88_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this) { gea_body_fn_decl_f20_88(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f20_196_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this) { return static_cast<double>(gea_body_fn_decl_f20_196(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_297_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_297(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_332_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f20_332(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_383_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f20_383(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_434_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_434(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_470_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_470(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_506_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f20_506(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_554_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f20_554(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_596_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return static_cast<double>(gea_body_fn_decl_f20_596(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_638_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) { return static_cast<double>(gea_body_fn_decl_f20_638(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_719_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_719(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_810_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) { return static_cast<double>(gea_body_fn_decl_f20_810(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9), std::forward<double>(gea_arg_10))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_896_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_896(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_948_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_948(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_977_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_977(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1008_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_1008(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1039_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_1039(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1070_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_1070(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1102_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_1102(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1134_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_1134(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1165_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_1165(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1224_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_1224(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1283_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_1283(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1342_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_1342(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1401_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_1401(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1460_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_1460(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1519_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_1519(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1552_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_1552(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1581_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_1581(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1620_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_1620(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1676_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_1676(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1732_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_1732(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1788_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_1788(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1844_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_1844(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1900_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_1900(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_1956_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_1956(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2012_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_2012(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2068_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_2068(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2124_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_2124(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2180_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_2180(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2236_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2236(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2265_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_2265(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2321_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2321(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2350_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_2350(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2406_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_2406(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2462_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_2462(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2499_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2499(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2528_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2528(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2557_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2557(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2586_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2586(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2615_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2615(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2644_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2644(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2673_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2673(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2702_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2702(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2731_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2731(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2761_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_2761(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2791_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_2791(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2822_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_2822(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2878_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_2878(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2915_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_2915(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2952_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_2952(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_2989_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_2989(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3026_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f20_3026(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3063_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3063(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3100_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3100(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3138_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_3138(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3153_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_3153(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3168_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_3168(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3183_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_3183(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3212_thunk(void*) { return gea_body_fn_decl_f20_3212(); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3221_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3221(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3234_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3234(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3251_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f20_3251(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3276_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f20_3276(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3301_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3301(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3314_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3314(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3327_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { return gea_body_fn_decl_f20_3327(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3352_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f20_3352(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3373_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f20_3373(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3394_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) { return gea_body_fn_decl_f20_3394(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3439_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3439(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3456_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) { return gea_body_fn_decl_f20_3456(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), std::forward<double>(gea_arg_7), std::forward<double>(gea_arg_8), std::forward<double>(gea_arg_9), std::forward<double>(gea_arg_10)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3509_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3509(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3522_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3522(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3535_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3535(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3548_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3548(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3561_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3561(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3574_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3574(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3587_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3587(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3600_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3600(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3613_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3613(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3630_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3630(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3647_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3647(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3664_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3664(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3681_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3681(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3698_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3698(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3715_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3715(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3728_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3728(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3741_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3741(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3754_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3754(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3771_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3771(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3788_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3788(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3805_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3805(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3822_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3822(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3839_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3839(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3856_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3856(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3873_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3873(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3890_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3890(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3907_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3907(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3924_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3924(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3941_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3941(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3954_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3954(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3971_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_3971(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_3984_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_3984(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4001_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4001(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4018_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4018(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4035_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4035(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4048_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4048(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4061_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4061(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4074_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4074(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4087_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4087(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4100_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4100(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4113_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4113(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4126_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4126(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4139_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4139(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4152_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4152(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4165_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4165(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4178_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4178(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4195_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4195(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4212_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4212(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4229_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4229(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4246_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4246(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4263_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4263(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4280_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4280(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4297_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f20_4297(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4314_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4314(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4327_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4327(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4340_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4340(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_4353_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f20_4353(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_208_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f7_208(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_261_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) { gea_body_fn_decl_f7_261(gea_this, static_cast<long long>(gea_arg_0), static_cast<long long>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3)); }
[[maybe_unused]] static void gea_body_fn_decl_f7_427_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this) { gea_body_fn_decl_f7_427(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f7_474_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f7_474(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f7_498_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f7_498(gea_this)); }
[[maybe_unused]] static void gea_body_fn_decl_f16_111_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { gea_body_fn_decl_f16_111(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5)); }
[[maybe_unused]] static void gea_body_fn_decl_f16_223_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this) { gea_body_fn_decl_f16_223(gea_this); }
[[maybe_unused]] static bool gea_body_fn_decl_f2_736_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { return gea_body_fn_decl_f2_736(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), static_cast<long long>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1784_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1784(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_2369_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { gea_body_fn_decl_f3_2369(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static bool gea_body_fn_decl_f3_2758_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_2758(gea_this); }
[[maybe_unused]] static bool gea_body_fn_decl_f3_2770_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_2770(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_2782_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_2782(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_2791_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_2791(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f3_3054_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { gea_body_fn_decl_f3_3054(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_3831_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_3831(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_3921_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_3921(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_3938_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_3938(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_4731_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return gea_body_fn_decl_f3_4731(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f1_72_thunk(void*, gea::Ref<gea::TypedArray<int32_t>> gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f1_72(std::forward<gea::Ref<gea::TypedArray<int32_t>>>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_1513_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f4_1513(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f4_1617_thunk(void*, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, double gea_arg_5, double gea_arg_6) { gea_body_fn_decl_f4_1617(std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_1), std::forward<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_2), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_3), std::forward<gea::Ref<gea::TypedArray<double>>>(gea_arg_4), static_cast<long long>(gea_arg_5), static_cast<long long>(gea_arg_6)); }
[[maybe_unused]] static void gea_body_fn_decl_f11_273_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { gea_body_fn_decl_f11_273(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f11_320_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11) { gea_body_fn_decl_f11_320(gea_this, static_cast<long long>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), std::forward<double>(gea_arg_5), std::forward<double>(gea_arg_6), static_cast<long long>(gea_arg_7), std::forward<double>(gea_arg_8), static_cast<long long>(gea_arg_9), std::forward<double>(gea_arg_10), static_cast<long long>(gea_arg_11)); }
[[maybe_unused]] static double gea_body_fn_decl_f11_920_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return gea_body_fn_decl_f11_920(gea_this); }
[[maybe_unused]] static void gea_body_fn_decl_f11_929_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this, double gea_arg_0, double gea_arg_1) { gea_body_fn_decl_f11_929(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f3_1320> gea_body_fn_decl_f20_118_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_118(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f11_115> gea_body_fn_decl_f20_157_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return gea_body_fn_decl_f20_157(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f20_248_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f20_248(gea_this, std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f7_16_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f7_16(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f7_40_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2) { return gea_body_fn_decl_f7_40(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2)); }
[[maybe_unused]] static bool gea_body_fn_decl_f7_70_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) { return gea_body_fn_decl_f7_70(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), std::forward<double>(gea_arg_2), std::forward<double>(gea_arg_3), std::forward<double>(gea_arg_4), static_cast<long long>(gea_arg_5)); }
[[maybe_unused]] static bool gea_body_fn_decl_f7_122_thunk(void*, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) { return gea_body_fn_decl_f7_122(std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1), static_cast<long long>(gea_arg_2), static_cast<long long>(gea_arg_3), static_cast<long long>(gea_arg_4)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_49_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f2_49(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f19_1656_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f19_1656(static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f19_1708_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f19_1708(static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f19_1760_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f19_1760(static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static double gea_body_fn_decl_f19_1816_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f19_1816(static_cast<long long>(gea_arg_0))); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_689_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_689(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_797_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_797(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_849_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_849(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_887_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_887(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_925_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_925(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_963_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_963(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_1001_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f3_1001(std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1905_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0, double gea_arg_1) { return static_cast<double>(gea_body_fn_decl_f3_1905(gea_this, std::forward<double>(gea_arg_0), std::forward<double>(gea_arg_1))); }
[[maybe_unused]] static std::string gea_body_fn_decl_f3_5301_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this, double gea_arg_0) { return gea_body_fn_decl_f3_5301(gea_this, std::forward<double>(gea_arg_0)); }
[[maybe_unused]] static bool gea_body_fn_decl_f10_31_thunk(void*, double gea_arg_0, double gea_arg_1) { return gea_body_fn_decl_f10_31(std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1)); }
[[maybe_unused]] static double gea_body_fn_decl_f10_51_thunk(void*, double gea_arg_0, double gea_arg_1, bool gea_arg_2) { return gea_body_fn_decl_f10_51(std::forward<double>(gea_arg_0), static_cast<long long>(gea_arg_1), std::forward<bool>(gea_arg_2)); }
[[maybe_unused]] static std::string gea_body_fn_decl_f4_93_thunk(void*, double gea_arg_0) { return gea_body_fn_decl_f4_93(static_cast<long long>(gea_arg_0)); }
[[maybe_unused]] static double gea_body_fn_decl_f18_588_thunk(void*, double gea_arg_0) { return static_cast<double>(gea_body_fn_decl_f18_588(std::forward<double>(gea_arg_0))); }
[[maybe_unused]] static gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f3_1320>>> gea_body_fn_decl_f20_52_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this) { return gea_body_fn_decl_f20_52(gea_this); }
[[maybe_unused]] static gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f11_115>>> gea_body_fn_decl_f20_63_thunk(void*, gea::Ref<gea_class_decl_f20_49> gea_this) { return gea_body_fn_decl_f20_63(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f2_1631_thunk(void*, gea::Ref<gea_class_decl_f2_1577> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_1631(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f19_1926_thunk(void*) { return static_cast<double>(gea_body_fn_decl_f19_1926()); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1451_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1451(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1482_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1482(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1566_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1566(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1647_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1647(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1683_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1683(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f7_178_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f7_178(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f7_183_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f7_183(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f7_188_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f7_188(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f7_193_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f7_193(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f7_198_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f7_198(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f7_203_thunk(void*, gea::Ref<gea_class_decl_f7_175> gea_this) { return static_cast<double>(gea_body_fn_decl_f7_203(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f16_58_thunk(void*, gea::Ref<gea_class_decl_f16_55> gea_this) { return static_cast<double>(gea_body_fn_decl_f16_58(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f2_1637_thunk(void*, gea::Ref<gea_class_decl_f2_1577> gea_this) { return static_cast<double>(gea_body_fn_decl_f2_1637(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1323_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1323(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1335_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1335(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1340_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1340(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1366_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1366(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1371_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1371(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1376_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1376(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1381_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1381(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1386_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1386(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1391_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1391(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1396_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1396(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1401_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1401(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1406_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1406(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1411_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1411(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1416_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1416(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1421_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1421(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1426_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1426(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1431_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1431(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1436_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1436(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1441_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1441(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1446_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1446(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1457_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1457(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1462_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1462(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1467_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1467(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1472_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1472(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1477_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1477(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1488_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1488(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1493_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1493(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1498_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1498(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1503_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1503(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1548_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1548(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1561_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1561(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1572_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1572(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1632_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1632(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1637_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1637(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1642_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1642(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1653_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1653(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1658_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1658(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1663_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1663(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1668_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1668(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1673_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1673(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1678_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1678(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1689_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1689(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1694_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1694(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1699_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return gea_body_fn_decl_f3_1699(gea_this); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1704_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1704(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1709_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1709(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1722_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1722(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1727_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1727(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1740_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1740(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1761_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1761(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f3_1766_thunk(void*, gea::Ref<gea_class_decl_f3_1320> gea_this) { return static_cast<double>(gea_body_fn_decl_f3_1766(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f11_118_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return static_cast<double>(gea_body_fn_decl_f11_118(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f11_123_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return static_cast<double>(gea_body_fn_decl_f11_123(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f11_128_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return static_cast<double>(gea_body_fn_decl_f11_128(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f11_133_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return static_cast<double>(gea_body_fn_decl_f11_133(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f11_138_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return static_cast<double>(gea_body_fn_decl_f11_138(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f11_247_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return static_cast<double>(gea_body_fn_decl_f11_247(gea_this)); }
[[maybe_unused]] static double gea_body_fn_decl_f11_268_thunk(void*, gea::Ref<gea_class_decl_f11_115> gea_this) { return static_cast<double>(gea_body_fn_decl_f11_268(gea_this)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f0_669> gea_construct_decl_f0_669(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f0_669::gea_method_state.get() != gea_method_state) gea_class_decl_f0_669::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f0_669> gea_this = gea::makeRef<gea_class_decl_f0_669>();
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f0_669> gea_construct_decl_f0_669_thunk(void* gea_environment) { return gea_construct_decl_f0_669(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f11_115> gea_construct_decl_f11_115(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f11_115::gea_method_state.get() != gea_method_state) gea_class_decl_f11_115::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f11_115> gea_this = gea::makeRef<gea_class_decl_f11_115>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_118(gea_this); gea_this->capacity = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_143(gea_this); gea_this->opcodes = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_151(gea_this); gea_this->x = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_159(gea_this); gea_this->y = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_167(gea_this); gea_this->w = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_175(gea_this); gea_this->h = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_183(gea_this); gea_this->p0 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_191(gea_this); gea_this->p1 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_199(gea_this); gea_this->p2 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_207(gea_this); gea_this->color = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_215(gea_this); gea_this->color2 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_223(gea_this); gea_this->textOffset = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_231(gea_this); gea_this->textLength = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_239(gea_this); gea_this->textArena = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_252(gea_this); gea_this->polyX = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f11_260(gea_this); gea_this->polyY = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f11_115> gea_construct_decl_f11_115_thunk(void* gea_environment) { return gea_construct_decl_f11_115(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f16_55> gea_construct_decl_f16_55(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f16_55::gea_method_state.get() != gea_method_state) gea_class_decl_f16_55::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f16_55> gea_this = gea::makeRef<gea_class_decl_f16_55>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f16_63(gea_this); gea_this->types = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f16_71(gea_this); gea_this->idA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f16_79(gea_this); gea_this->idB = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f16_87(gea_this); gea_this->idC = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f16_95(gea_this); gea_this->valA = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f16_103(gea_this); gea_this->valB = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f16_55> gea_construct_decl_f16_55_thunk(void* gea_environment) { return gea_construct_decl_f16_55(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f18_646> gea_construct_decl_f18_646(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f18_646::gea_method_state.get() != gea_method_state) gea_class_decl_f18_646::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f18_646> gea_this = gea::makeRef<gea_class_decl_f18_646>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f18_649(gea_this); gea_this->modScratch = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f18_646> gea_construct_decl_f18_646_thunk(void* gea_environment) { return gea_construct_decl_f18_646(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f2_1577> gea_construct_decl_f2_1577(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f2_1577::gea_method_state.get() != gea_method_state) gea_class_decl_f2_1577::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f2_1577> gea_this = gea::makeRef<gea_class_decl_f2_1577>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_1580(gea_this); gea_this->curveL = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_1589(gea_this); gea_this->curveR = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_1598(gea_this); gea_this->stepGridFractions = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_1610(gea_this); gea_this->stepDurs = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_1619(gea_this); gea_this->stepStarts = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f2_1631(gea_this); gea_this->cachedRevision = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f2_1577> gea_construct_decl_f2_1577_thunk(void* gea_environment) { return gea_construct_decl_f2_1577(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f20_49> gea_construct_decl_f20_49(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f20_49::gea_method_state.get() != gea_method_state) gea_class_decl_f20_49::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f20_49> gea_this = gea::makeRef<gea_class_decl_f20_49>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f20_52(gea_this); gea_this->states = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f20_63(gea_this); gea_this->buffers = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f20_74(gea_this); gea_this->controller = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f20_81(gea_this); gea_this->renderer = gea_field_initializer_value; }
gea_body_fn_decl_f20_88(gea_this);
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f20_49> gea_construct_decl_f20_49_thunk(void* gea_environment) { return gea_construct_decl_f20_49(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f3_1320> gea_construct_decl_f3_1320(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f3_1320::gea_method_state.get() != gea_method_state) gea_class_decl_f3_1320::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f3_1320> gea_this = gea::makeRef<gea_class_decl_f3_1320>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1323(gea_this); gea_this->depth = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1328(gea_this); gea_this->gate = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1335(gea_this); gea_this->mix = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1345(gea_this); gea_this->attackNorm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1352(gea_this); gea_this->releaseNorm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1359(gea_this); gea_this->outputNorm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1366(gea_this); gea_this->internalBpm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1371(gea_this); gea_this->effectiveBpm = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1376(gea_this); gea_this->syncEnabled = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1381(gea_this); gea_this->divisionIndex = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1386(gea_this); gea_this->activeLength = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1391(gea_this); gea_this->shapeId = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1416(gea_this); gea_this->quantize = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1426(gea_this); gea_this->presetIndex = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1446(gea_this); gea_this->openOverlay = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1451(gea_this); gea_this->popoverStepIndex = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1457(gea_this); gea_this->popoverDragControl = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1482(gea_this); gea_this->pendingBank = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1508(gea_this); gea_this->stepEnabled = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1516(gea_this); gea_this->stepTie = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1524(gea_this); gea_this->stepRatchet = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1532(gea_this); gea_this->stepLevel = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1540(gea_this); gea_this->stepGateOverride = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1553(gea_this); gea_this->tapTimesMs = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1566(gea_this); gea_this->tapLastMs = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1572(gea_this); gea_this->randomSeed = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1577(gea_this); gea_this->undoEnabled = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1588(gea_this); gea_this->undoTie = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1599(gea_this); gea_this->undoRatchet = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1610(gea_this); gea_this->undoLevel = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1621(gea_this); gea_this->undoGate = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1647(gea_this); gea_this->activeDragKnob = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1678(gea_this); gea_this->stepDragMode = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1683(gea_this); gea_this->stepDragStartStep = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1699(gea_this); gea_this->stepDragStartLevel = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1704(gea_this); gea_this->stepDragPaintTarget = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1714(gea_this); gea_this->stepDragPaintedMask = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1722(gea_this); gea_this->hoverTarget = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1727(gea_this); gea_this->pressedTarget = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1732(gea_this); gea_this->envelopeCache = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1740(gea_this); gea_this->envelopeRevision = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1745(gea_this); gea_this->events = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1753(gea_this); gea_this->dirtyRegion = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1761(gea_this); gea_this->dirty = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f3_1766(gea_this); gea_this->revision = gea_field_initializer_value; }
gea_body_fn_decl_f3_1771(gea_this);
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f3_1320> gea_construct_decl_f3_1320_thunk(void* gea_environment) { return gea_construct_decl_f3_1320(static_cast<gea::NativeClassMethodState*>(gea_environment)); }
[[maybe_unused]] static gea::Ref<gea_class_decl_f7_175> gea_construct_decl_f7_175(gea::NativeClassMethodState* gea_method_state) {
if (gea_class_decl_f7_175::gea_method_state.get() != gea_method_state) gea_class_decl_f7_175::gea_method_state = gea::Ref<gea::NativeClassMethodState>::adopt(gea_method_state, true);
gea::Ref<gea_class_decl_f7_175> gea_this = gea::makeRef<gea_class_decl_f7_175>();
{ auto gea_field_initializer_value = gea_body_fn_decl_f7_178(gea_this); gea_this->hasDirty = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f7_183(gea_this); gea_this->isFull = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f7_198(gea_this); gea_this->x1 = gea_field_initializer_value; }
{ auto gea_field_initializer_value = gea_body_fn_decl_f7_203(gea_this); gea_this->y1 = gea_field_initializer_value; }
return gea_this;
}
[[maybe_unused]] static gea::Ref<gea_class_decl_f7_175> gea_construct_decl_f7_175_thunk(void* gea_environment) { return gea_construct_decl_f7_175(static_cast<gea::NativeClassMethodState*>(gea_environment)); }

gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_63(const gea::Ref<gea_class_decl_f16_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((256)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_71(const gea::Ref<gea_class_decl_f16_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((256)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_79(const gea::Ref<gea_class_decl_f16_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((256)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f16_87(const gea::Ref<gea_class_decl_f16_55>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((256)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f16_95(const gea::Ref<gea_class_decl_f16_55>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((256)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f16_103(const gea::Ref<gea_class_decl_f16_55>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((256)))));
}
void gea_body_fn_decl_f16_235(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_111(gea_this, (1), (b0), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f16_254(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0, double gea_arg_1) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_111(gea_this, (2), (b0), (0), (0), (gea_arg_1), (0));
return;
}
void gea_body_fn_decl_f16_276(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_111(gea_this, (3), (b0), (0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f16_295(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0, double gea_arg_1) {
long long b0;
b0 = gea_arg_0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_111(gea_this, (4), (b0), (0), (0), (gea_arg_1), (0));
return;
}
void gea_body_fn_decl_f16_317(const gea::Ref<gea_class_decl_f16_55>& gea_this, double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7) {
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
gea_body_fn_decl_f16_111(gea_this, (5), (gea_arg_0), (gea_arg_1), (b4), (gea_arg_6), (gea_arg_7));
return;
}
}
}
void gea_body_fn_decl_f16_409(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0) {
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
gea_body_fn_decl_f16_111(gea_this, (6), v1, (0), (0), v0, (0));
return;
}
void gea_body_fn_decl_f16_436(const gea::Ref<gea_class_decl_f16_55>& gea_this, double gea_arg_0, double gea_arg_1) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_111(gea_this, (7), (gea_arg_0), (0), (0), (gea_arg_1), (0));
return;
}
[[maybe_unused]] void gea_body_region_node_f2_SourceFile_0_module_body() {
double v9;
gea::ConstructorObject<gea::Ref<gea_class_decl_f2_1577>()> v13;
gea_global_decl_f2_49 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f2_49_thunk, nullptr});
gea_global_decl_f2_193 = (gea::CallableObject<double(double, double, double, double, double)>{&gea_body_fn_decl_f2_193_thunk, nullptr});
gea_global_decl_f2_314 = (gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f2_314_thunk, nullptr});
gea_global_decl_f2_433 = (gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f2_433_thunk, nullptr});
gea_global_decl_f2_563 = (gea::CallableObject<double(double, double, double, double, double, double)>{&gea_body_fn_decl_f2_563_thunk, nullptr});
gea_global_decl_f2_736 = (gea::CallableObject<bool(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, double, double, double)>{&gea_body_fn_decl_f2_736_thunk, nullptr});
gea_global_decl_f2_844 = (gea::CallableObject<bool(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, double, double, double)>{&gea_body_fn_decl_f2_844_thunk, nullptr});
gea_global_decl_f2_909 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f2_909_thunk, nullptr});
gea_global_decl_f2_12 = (256);
gea_global_decl_f2_18 = (32);
gea_global_decl_f2_23 = (4.5);
v9 = gea::host::Math::detail::exp_invoke(nullptr, static_cast<double>((-(4.5))));
gea_global_decl_f2_28 = ((1) - v9);
gea_global_decl_f2_41 = (gea::host::Math::detail::exp_invoke(nullptr, static_cast<double>((-(4.5)))));
v13 = gea::ConstructorObject<gea::Ref<gea_class_decl_f2_1577>()>{&gea_construct_decl_f2_1577_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f2_1577>()};
gea_global_decl_f2_1577 = std::move(v13);
return;
}
double gea_body_fn_decl_f2_193(long long gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4) {
long long b0;
double b1;
double b2;
double b3;
double v11;
double b4;
double b5;
b0 = gea_arg_0;
b1 = (gea_body_fn_decl_f7_40((gea_arg_2), (30), (300)));
b2 = (gea_body_fn_decl_f2_49((gea_arg_3)));
b3 = (gea::float64Product(((60) / (b1)) * (b2)));
v11 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_1)));
b4 = (gea_body_fn_decl_f7_40(v11, (1), (32)));
b5 = (gea_body_fn_decl_f7_40((gea_arg_4), (0.5), (0.75)));
if (!((gea::remainder((b4), (2))) == (1))) goto block6;
{
bool v0;
v0 = ((b0) == ((b4) - (1)));
if (!(v0)) goto block6;
return (b3);
}
block6:
{
double v1;
if (!(((gea::integerBitwiseAnd((b0), (1)))) == 0LL)) goto block8;
v1 = (gea::float64Product((gea::float64Product((2) * (b3))) * (b5)));
goto block9;
block8:
v1 = (gea::float64Product((gea::float64Product((2) * (b3))) * ((1) - (b5))));
block9:
return v1;
}
}
double gea_body_fn_decl_f2_314(double gea_arg_0, double gea_arg_1) {
double b0;
b0 = (gea_body_fn_decl_f7_16((gea_arg_0)));
if (!((b0) <= (0))) goto block3;
return (0);
block3:
if (!((b0) >= (1))) goto block6;
return (1);
block6:
if (!((gea_arg_1) == (0))) goto block9;
return (b0);
block9:
if (!((gea_arg_1) == (1))) goto block12;
{
double v11;
double v14;
v11 = gea::host::Math::PI;
v14 = gea::host::Math::detail::cos_invoke(nullptr, static_cast<double>((gea::float64Product(v11 * (b0)))));
return (gea::float64Product((0.5) * ((1) - v14)));
}
block12:
if (!((gea_arg_1) == (2))) goto block15;
{
double v22;
v22 = gea::host::Math::detail::exp_invoke(nullptr, static_cast<double>((gea::float64Product((-(4.5)) * (b0)))));
return (((1) - v22) / (gea_global_decl_f2_28));
}
block15:
if (!((gea_arg_1) == (3))) goto block18;
{
double v28;
double v31;
double b1;
v28 = gea::host::Math::PI;
v31 = gea::host::Math::detail::cos_invoke(nullptr, static_cast<double>((gea::float64Product(v28 * (b0)))));
b1 = (gea::float64Product((0.5) * ((1) - v31)));
return (gea::host::Math::detail::pow_invoke(nullptr, static_cast<double>((b1)), static_cast<double>((0.72))));
}
block18:
return (b0);
}
double gea_body_fn_decl_f2_433(double gea_arg_0, double gea_arg_1) {
double b0;
b0 = (gea_body_fn_decl_f7_16((gea_arg_0)));
if (!((b0) <= (0))) goto block3;
return (1);
block3:
if (!((b0) >= (1))) goto block6;
return (0);
block6:
if (!((gea_arg_1) == (0))) goto block9;
return ((1) - (b0));
block9:
if (!((gea_arg_1) == (1))) goto block12;
{
double v12;
double v15;
v12 = gea::host::Math::PI;
v15 = gea::host::Math::detail::cos_invoke(nullptr, static_cast<double>((gea::float64Product(v12 * (b0)))));
return (gea::float64Product((0.5) * ((1) + v15)));
}
block12:
if (!((gea_arg_1) == (2))) goto block15;
{
double v23;
v23 = gea::host::Math::detail::exp_invoke(nullptr, static_cast<double>((gea::float64Product((-(4.5)) * (b0)))));
return ((v23 - (gea_global_decl_f2_41)) / (gea_global_decl_f2_28));
}
block15:
if (!((gea_arg_1) == (3))) goto block18;
{
double b1;
double b2;
b1 = ((1) - (b0));
b2 = (gea::float64Product((gea::float64Product((b1) * (b1))) * ((3) - (gea::float64Product((2) * (b1))))));
return (gea::host::Math::detail::pow_invoke(nullptr, static_cast<double>((b2)), static_cast<double>((1.45))));
}
block18:
return ((1) - (b0));
}
double gea_body_fn_decl_f2_563(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) {

if (!((gea_arg_1) <= (0))) goto block3;
return (0);
block3:
{
double v8;
double v10;
double b0;
v8 = gea_arg_1;
v10 = gea_body_fn_decl_f7_40((gea_arg_2), (0.01), (1));
b0 = (gea::float64Product(v8 * v10));
if ((gea_arg_0) < (0)) goto block7;
{
bool v0;
v0 = ((gea_arg_0) >= (b0));
if (v0) goto block7;
{
double v1;
if (!((gea_arg_3) > (0))) goto block11;
v1 = (gea_arg_3);
goto block12;
block11:
v1 = (0);
block12:
{
double v2;
double b1;
b1 = v1;
if (!((gea_arg_4) > (0))) goto block14;
v2 = (gea_arg_4);
goto block15;
block14:
v2 = (0);
block15:
{
double b2;
double b3;
b2 = v2;
b3 = ((b1) + (b2));
if (!((b3) > (b0))) goto block21;
{
bool v3;
v3 = ((b3) > (0));
if (!(v3)) goto block21;
{
double b4;
b4 = ((b0) / (b3));
b1 = (gea::float64Product((b1) * (b4)));
b2 = (gea::float64Product((b2) * (b4)));
}
}
block21:
if (!((b1) > (0))) goto block27;
{
bool v4;
v4 = ((gea_arg_0) < (b1));
if (!(v4)) goto block27;
return (gea_body_fn_decl_f2_314(((gea_arg_0) / (b1)), (gea_arg_5)));
}
block27:
{
double b5;
b5 = ((b0) - (b2));
if (!((b2) > (0))) goto block33;
{
bool v5;
v5 = ((gea_arg_0) >= (b5));
if (!(v5)) goto block33;
return (gea_body_fn_decl_f2_433((((gea_arg_0) - (b5)) / (b2)), (gea_arg_5)));
}
block33:
return (1);
}
}
}
}
}
block7:
return (0);
}
}
bool gea_body_fn_decl_f2_844(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5) {
long long b0;
double b1;
b0 = gea_arg_3;
b1 = (gea::remainder((((gea::remainder(((gea::remainder((gea_arg_4), (gea_arg_5))) + (gea_arg_5)), (gea_arg_5))) - (1)) + (gea_arg_5)), (gea_arg_5)));
return (gea_body_fn_decl_f2_736(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), (b0), (b1), (gea_arg_5)));
}
double gea_body_fn_decl_f2_909_stable_borrow(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13) {
long long b0;
double b1;
double b2;
b0 = gea_arg_5;
b1 = (gea::remainder(((gea::remainder((gea_arg_6), (gea_arg_7))) + (gea_arg_7)), (gea_arg_7)));
b2 = ((b0) + (b1));
if (((gea_arg_0->elementAt((b2)))) == 0LL) goto block4;
{
bool v0;
v0 = ((gea_arg_9) <= (0));
if (v0) goto block4;
{
double v1;
double b3;
double v37;
double b4;
double b5;
b3 = (gea_body_fn_decl_f7_16((gea_arg_3->elementAtIndex((b2)))));
v37 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_2->elementIntegerAtIndex((b2)))));
b4 = (gea_body_fn_decl_f7_40(v37, (1), (4)));
b5 = (gea_arg_4->elementAtIndex((b2)));
if (!((b5) >= (0))) goto block8;
{
double v44;
v44 = gea_body_fn_decl_f7_40((b5), (0.01), (1));
v1 = v44;
goto block9;
}
block8:
{
double v46;
v46 = gea_body_fn_decl_f7_40((gea_arg_10), (0.01), (1));
v1 = v46;
}
block9:
{
double b6;
b6 = v1;
if (!((b4) > (1))) goto block12;
{
double b7;
double b8;
b7 = ((gea_arg_9) / (b4));
b8 = (gea::host::Math::detail::floor_invoke(nullptr, static_cast<double>(((gea_arg_8) / (b7)))));
if (!((b8) < (0))) goto block15;
b8 = (0);
block15:
if (!((b8) >= (b4))) goto block18;
b8 = ((b4) - (1));
block18:
{
double b9;
double b10;
b9 = ((gea_arg_8) - (gea::float64Product((b8) * (b7))));
b10 = (gea_body_fn_decl_f2_563((b9), (b7), (b6), (gea_arg_11), (gea_arg_12), (gea_arg_13)));
return (gea::float64Product((b10) * (b3)));
}
}
block12:
{
bool b11;
bool b12;
b11 = (gea_body_fn_decl_f2_844(gea_arg_0, gea_arg_1, gea_arg_2, (b0), (b1), (gea_arg_7)));
b12 = (gea_body_fn_decl_f2_736(gea_arg_0, gea_arg_1, gea_arg_2, (b0), (b1), (gea_arg_7)));
if (!(!(b11))) goto block24;
{
bool v2;
v2 = (!(b12));
if (!(v2)) goto block24;
{
double b13;
b13 = (gea_body_fn_decl_f2_563((gea_arg_8), (gea_arg_9), (b6), (gea_arg_11), (gea_arg_12), (gea_arg_13)));
return (gea::float64Product((b13) * (b3)));
}
}
block24:
if (!(!(b11))) goto block30;
{
bool v3;
v3 = (b12);
if (!(v3)) goto block30;
{
double v4;
if (!((gea_arg_11) > (0))) goto block32;
v4 = (gea_arg_11);
goto block33;
block32:
v4 = (0);
block33:
{
double v5;
double b14;
b14 = v4;
if (!((b14) < (gea_arg_9))) goto block35;
v5 = (b14);
goto block36;
block35:
v5 = (gea_arg_9);
block36:
{
double b15;
b15 = v5;
if (!((b15) > (0))) goto block42;
{
bool v6;
v6 = ((gea_arg_8) < (b15));
if (!(v6)) goto block42;
{
double v120;
v120 = gea_body_fn_decl_f2_314(((gea_arg_8) / (b15)), (gea_arg_13));
return (gea::float64Product(v120 * (b3)));
}
}
block42:
return (b3);
}
}
}
}
block30:
{
double b16;
b16 = (gea_body_fn_decl_f7_16((gea_arg_3->elementAt(((b0) + (gea::remainder((((b1) - (1)) + (gea_arg_7)), (gea_arg_7))))))));
if (!(b11)) goto block48;
{
bool v7;
v7 = (b12);
if (!(v7)) goto block48;
{
double v139;
v139 = std::fabs(static_cast<double>(((b3) - (b16))));
if (!(v139 < (0.000001))) goto block51;
return (b3);
block51:
{
double v8;
double b17;
double b18;
b17 = (gea::float64Product((gea_arg_9) * (0.35)));
b18 = (gea_body_fn_decl_f7_40((gea_arg_11), (0.006), (0.04)));
if (!((b17) < (b18))) goto block53;
v8 = (b17);
goto block54;
block53:
v8 = (b18);
block54:
{
double b19;
b19 = v8;
if (!((b19) > (0))) goto block60;
{
bool v9;
v9 = ((gea_arg_8) < (b19));
if (!(v9)) goto block60;
{
double b20;
b20 = ((gea_arg_8) / (b19));
return ((b16) + (gea::float64Product(((b3) - (b16)) * (gea::float64Product((gea::float64Product((b20) * (b20))) * ((3) - (gea::float64Product((2) * (b20)))))))));
}
}
block60:
return (b3);
}
}
}
}
block48:
{
double b21;
b21 = (gea::float64Product((gea_arg_9) * (b6)));
if (!((gea_arg_8) >= (b21))) goto block63;
return (0);
block63:
{
double v10;
if (!((gea_arg_12) > (0))) goto block65;
v10 = (gea_arg_12);
goto block66;
block65:
v10 = (0);
block66:
{
double v11;
double b22;
b22 = v10;
if (!((b22) < (b21))) goto block68;
v11 = (b22);
goto block69;
block68:
v11 = (b21);
block69:
{
double b23;
double b24;
double b25;
double v194;
b23 = v11;
b24 = ((b21) - (b23));
b25 = (b3);
v194 = std::fabs(static_cast<double>(((b3) - (b16))));
if (!(v194 >= (0.000001))) goto block72;
{
double v12;
double b26;
b26 = (gea::float64Product((gea_arg_9) * (0.35)));
if (!((b26) < (b24))) goto block74;
v12 = (b26);
goto block75;
block74:
v12 = (b24);
block75:
{
double v13;
double b27;
b27 = v12;
if (!((b27) > (0.001))) goto block77;
v13 = (b27);
goto block78;
block77:
v13 = (0.001);
block78:
{
double v14;
double b28;
double b29;
b28 = v13;
b29 = (gea_body_fn_decl_f7_40((gea_arg_11), (0.006), (0.04)));
if (!((b28) < (b29))) goto block80;
v14 = (b28);
goto block81;
block80:
v14 = (b29);
block81:
{
double b30;
b30 = v14;
if (!((b30) > (0))) goto block72;
{
bool v15;
v15 = ((gea_arg_8) < (b30));
if (!(v15)) goto block72;
{
double b31;
b31 = ((gea_arg_8) / (b30));
b25 = ((b16) + (gea::float64Product(((b3) - (b16)) * (gea::float64Product((gea::float64Product((b31) * (b31))) * ((3) - (gea::float64Product((2) * (b31)))))))));
}
}
}
}
}
}
block72:
if (!((b23) > (0))) goto block93;
{
bool v16;
v16 = ((gea_arg_8) >= (b24));
if (!(v16)) goto block93;
{
double b32;
b32 = (gea_body_fn_decl_f2_433((((gea_arg_8) - (b24)) / (b23)), (gea_arg_13)));
return (gea::float64Product((b25) * (b32)));
}
}
block93:
return (b25);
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
return (0);
}
double gea_body_fn_decl_f2_909(gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13) {
return gea_body_fn_decl_f2_909_stable_borrow(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, std::move(gea_arg_5), std::move(gea_arg_6), std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10), std::move(gea_arg_11), std::move(gea_arg_12), std::move(gea_arg_13));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1580(const gea::Ref<gea_class_decl_f2_1577>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((256)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1589(const gea::Ref<gea_class_decl_f2_1577>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((256)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1598(const gea::Ref<gea_class_decl_f2_1577>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) + (1))))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1610(const gea::Ref<gea_class_decl_f2_1577>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f2_1619(const gea::Ref<gea_class_decl_f2_1577>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) + (1))))));
}
void gea_body_fn_decl_f2_1642_stable_borrow(const gea::Ref<gea_class_decl_f2_1577>& gea_this, double gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, const gea::Ref<gea::TypedArray<double>>& gea_arg_5, long long gea_arg_6, long long gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13, double gea_arg_14, double gea_arg_15, double gea_arg_16, double gea_arg_17, double gea_arg_18) {
long long b12;
long long b13;
b12 = gea_arg_6;
b13 = gea_arg_7;
if (!((gea_this->cachedRevision) == (gea_arg_0))) goto block3;
return;
block3:
{
double v12;
double b14;
double v15;
double b15;
double v18;
double b16;
double b17;
double b2;
long long b0;
double v22;
double v23;
double v24;
double v25;
double v26;
gea_this->cachedRevision = (gea_arg_0);
gea_this->computeCount = ((gea_this->computeCount) + (1));
v12 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_8)));
b14 = (gea_body_fn_decl_f7_40(v12, (1), (32)));
v15 = gea_body_fn_decl_f7_40((gea_arg_13), (0.1), (150));
b15 = (gea::float64Product(v15 * (0.001)));
v18 = gea_body_fn_decl_f7_40((gea_arg_14), (0.1), (250));
b16 = (gea::float64Product(v18 * (0.001)));
b17 = (gea_body_fn_decl_f7_16((gea_arg_16)));
b2 = (0);
b0 = (0);
v22 = b14;
v23 = b14;
v24 = gea_arg_9;
v25 = gea_arg_10;
v26 = gea_arg_11;
block4:
if (!((b0) < gea::integerBoundLess(v22))) goto block8;
{
double b1;
gea_this->stepStarts->setElementAtIndex((b0), (b2));
b1 = (gea_body_fn_decl_f2_193((b0), v23, v24, v25, v26));
gea_this->stepDurs->setElementAtIndex((b0), (b1));
b2 = ((b2) + (b1));
b0 = ((b0) + 1);
goto block4;
}
block8:
{
double v0;
gea_this->stepStarts->setElement((b14), (b2));
if (!((b2) > (0))) goto block10;
v0 = ((1) / (b2));
goto block11;
block10:
v0 = (0);
block11:
{
double b18;
long long b19;
double v46;
double v47;
b18 = v0;
b19 = (0);
v46 = b14;
v47 = b18;
block12:
if (!((b19) <= gea::integerBoundLessEqual(v46))) goto block16;
gea_this->stepGridFractions->setElementAtIndex((b19), (gea::float64Product((gea_this->stepStarts->elementAtIndex((b19))) * v47)));
b19 = ((b19) + 1);
goto block12;
block16:
{
double v1;
if (!((gea_arg_17) == (1))) goto block18;
{
double v59;
v59 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_18)));
v1 = (gea::remainder(((gea::remainder(v59, (b14))) + (b14)), (b14)));
goto block19;
}
block18:
v1 = (0);
block19:
{
double b20;
bool b21;
bool b22;
bool b23;
long long b3;
long long b4;
double v72;
double v73;
double v74;
long long v75;
double v76;
double v77;
double v78;
double v79;
double v80;
double v81;
double v82;
double v83;
bool v84;
b20 = v1;
b21 = ((gea_arg_17) == (2));
b22 = ((gea_arg_17) == (3));
b23 = ((gea_arg_17) != (0));
b3 = (0);
b4 = (0);
v72 = b14;
v73 = v72 - (1);
v74 = b2;
v75 = b12;
v76 = b14;
v77 = gea_arg_12;
v78 = b15;
v79 = b16;
v80 = gea_arg_15;
v81 = b17;
v82 = (1) - v81;
v83 = b17;
v84 = b23;
block20:
if (!(((b4)) < 256LL)) goto block24;
{
double b11;
double v90;
b11 = (gea::float64Product((static_cast<double>((b4)) / static_cast<double>((256))) * v74));
v90 = b11;
block25:
if (!((b3) < gea::integerBoundLess(v73))) goto block31;
{
bool v2;
v2 = (v90 >= (gea_this->stepStarts->elementAtIndex(((b3) + (1)))));
if (!(v2)) goto block31;
b3 = ((b3) + (1));
goto block25;
}
block31:
{
double v3;
double b10;
b10 = (gea_this->stepDurs->elementAtIndex((b3)));
if (!((b11) > (gea_this->stepStarts->elementAtIndex((b3))))) goto block33;
v3 = ((b11) - (gea_this->stepStarts->elementAtIndex((b3))));
goto block34;
block33:
v3 = (0);
block34:
{
double b8;
double b9;
long long v113;
double v115;
b8 = v3;
b9 = (gea_body_fn_decl_f2_909_stable_borrow(gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, gea_arg_5, v75, (b3), v76, (b8), (b10), v77, v78, v79, v80));
v113 = b4;
v115 = gea_body_fn_decl_f7_16((b9));
gea_this->curveL->setElementAtIndex(v113, (v82 + (gea::float64Product(v83 * v115))));
if (v84) goto block35;
goto block36;
block21:
b4 = ((b4) + 1);
goto block20;
block35:
{
long long v4;
double b7;
b7 = (gea::remainder(((b3) + (b20)), (b14)));
if (!(b22)) goto block38;
v4 = (b13);
goto block39;
block38:
v4 = (b12);
block39:
{
long long b6;
double b5;
b6 = v4;
b5 = (gea_body_fn_decl_f2_909_stable_borrow(gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, gea_arg_5, (b6), (b7), (b14), (b8), (b10), (gea_arg_12), (b15), (b16), (gea_arg_15)));
if (!(b21)) goto block42;
b5 = ((1) - (b5));
block42:
{
long long v141;
double v143;
double v144;
double v146;
v141 = b4;
v143 = (1) - (b17);
v144 = b17;
v146 = gea_body_fn_decl_f7_16((b5));
gea_this->curveR->setElementAtIndex(v141, (v143 + (gea::float64Product(v144 * v146))));
goto block21;
}
}
}
block36:
gea_this->curveR->setElementAtIndex((b4), (gea_this->curveL->elementAtIndex((b4))));
goto block21;
}
}
}
block24:
return;
}
}
}
}
}
}
void gea_body_fn_decl_f2_1642(const gea::Ref<gea_class_decl_f2_1577>& gea_this, double gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, gea::Ref<gea::TypedArray<double>> gea_arg_5, long long gea_arg_6, long long gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10, double gea_arg_11, double gea_arg_12, double gea_arg_13, double gea_arg_14, double gea_arg_15, double gea_arg_16, double gea_arg_17, double gea_arg_18) {
return gea_body_fn_decl_f2_1642_stable_borrow(gea_this, std::move(gea_arg_0), gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, gea_arg_5, std::move(gea_arg_6), std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10), std::move(gea_arg_11), std::move(gea_arg_12), std::move(gea_arg_13), std::move(gea_arg_14), std::move(gea_arg_15), std::move(gea_arg_16), std::move(gea_arg_17), std::move(gea_arg_18));
}
double gea_body_fn_decl_f19_1778(double gea_arg_0) {
double b0;
b0 = (gea::host::Math::detail::floor_invoke(nullptr, static_cast<double>(((gea_arg_0) / (4)))));
return (((32) + (gea::float64Product((gea_arg_0) * (static_cast<long long>((54)) + (8))))) + (gea::float64Product((b0) * (8))));
}
double gea_body_fn_decl_f19_1847(double gea_arg_0) {
double v1;
double b0;
v1 = gea_body_fn_decl_f19_1778((gea_arg_0));
b0 = ((v1 + (gea::float64Product((54) * (0.5)))) - (gea::float64Product((252) * (0.5))));
if (!(gea::integerBoundGreater((b0)) < (static_cast<long long>((16)) + (4)))) goto block3;
b0 = (static_cast<long long>((16)) + (4));
block3:
if (!(gea::integerBoundLess(((b0) + (252))) > ((static_cast<long long>((1080)) - (16)) - (4)))) goto block6;
b0 = (((static_cast<long long>((1080)) - (16)) - (4)) - (252));
block6:
return (b0);
}
[[maybe_unused]] void gea_body_region_node_f3_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f3_1320>()> v26;
gea_global_decl_f3_447 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_447_thunk, nullptr});
gea_global_decl_f3_471 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_471_thunk, nullptr});
gea_global_decl_f3_502 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_502_thunk, nullptr});
gea_global_decl_f3_526 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_526_thunk, nullptr});
gea_global_decl_f3_557 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_557_thunk, nullptr});
gea_global_decl_f3_579 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_579_thunk, nullptr});
gea_global_decl_f3_607 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_607_thunk, nullptr});
gea_global_decl_f3_629 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_629_thunk, nullptr});
gea_global_decl_f3_671 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f3_671_thunk, nullptr});
gea_global_decl_f3_689 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_689_thunk, nullptr});
gea_global_decl_f3_797 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_797_thunk, nullptr});
gea_global_decl_f3_849 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_849_thunk, nullptr});
gea_global_decl_f3_887 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_887_thunk, nullptr});
gea_global_decl_f3_925 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_925_thunk, nullptr});
gea_global_decl_f3_963 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_963_thunk, nullptr});
gea_global_decl_f3_1001 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_1001_thunk, nullptr});
gea_global_decl_f3_1123 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_1123_thunk, nullptr});
gea_global_decl_f3_1205 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_1205_thunk, nullptr});
gea_global_decl_f3_1289 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f3_1289_thunk, nullptr});
gea_global_decl_f3_74 = (100);
gea_global_decl_f3_80 = (101);
gea_global_decl_f3_86 = (102);
gea_global_decl_f3_92 = (103);
gea_global_decl_f3_98 = (104);
gea_global_decl_f3_104 = (105);
gea_global_decl_f3_110 = (106);
gea_global_decl_f3_116 = (107);
gea_global_decl_f3_122 = (108);
gea_global_decl_f3_128 = (109);
gea_global_decl_f3_134 = (110);
gea_global_decl_f3_140 = (111);
gea_global_decl_f3_146 = (112);
gea_global_decl_f3_152 = (113);
gea_global_decl_f3_158 = (114);
gea_global_decl_f3_164 = (115);
gea_global_decl_f3_170 = (116);
gea_global_decl_f3_176 = (117);
gea_global_decl_f3_182 = (118);
gea_global_decl_f3_188 = (0);
gea_global_decl_f3_194 = (1);
gea_global_decl_f3_200 = (2);
gea_global_decl_f3_206 = (3);
gea_global_decl_f3_212 = (4);
gea_global_decl_f3_218 = (5);
gea_global_decl_f3_224 = (6);
gea_global_decl_f3_230 = (32);
gea_global_decl_f3_236 = (static_cast<long long>((32)) * (4));
gea_global_decl_f3_245 = (16);
gea_global_decl_f3_251 = (16);
gea_global_decl_f3_257 = (14);
gea_global_decl_f3_263 = (6);
gea_global_decl_f3_269 = (4);
gea_global_decl_f3_275 = (4);
gea_global_decl_f3_281 = (0.94);
gea_global_decl_f3_287 = (0.25);
gea_global_decl_f3_293 = (0.4);
gea_global_decl_f3_299 = (0);
gea_global_decl_f3_305 = (1);
gea_global_decl_f3_311 = (2);
gea_global_decl_f3_317 = (3);
gea_global_decl_f3_323 = (4);
gea_global_decl_f3_329 = (0);
gea_global_decl_f3_335 = (1);
gea_global_decl_f3_341 = (2);
gea_global_decl_f3_347 = (3);
gea_global_decl_f3_353 = (0);
gea_global_decl_f3_359 = (1);
gea_global_decl_f3_365 = (2);
gea_global_decl_f3_371 = (32);
gea_global_decl_f3_376 = (0.1);
gea_global_decl_f3_381 = (150);
gea_global_decl_f3_386 = ((150) / (0.1));
gea_global_decl_f3_394 = (gea::host::Math::detail::log_invoke(nullptr, static_cast<double>((1500))));
gea_global_decl_f3_403 = (0.1);
gea_global_decl_f3_408 = (250);
gea_global_decl_f3_413 = ((250) / (0.1));
gea_global_decl_f3_421 = (gea::host::Math::detail::log_invoke(nullptr, static_cast<double>((2500))));
gea_global_decl_f3_430 = (-(24));
gea_global_decl_f3_436 = (12);
gea_global_decl_f3_441 = (static_cast<long long>((12)) - (-24));
v26 = gea::ConstructorObject<gea::Ref<gea_class_decl_f3_1320>()>{&gea_construct_decl_f3_1320_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f3_1320>()};
gea_global_decl_f3_1320 = std::move(v26);
return;
}
double gea_body_fn_decl_f3_447(double gea_arg_0) {
double v1;
double v2;
v1 = gea_body_fn_decl_f7_16((gea_arg_0));
v2 = gea::host::Math::detail::pow_invoke(nullptr, static_cast<double>((1500)), static_cast<double>(v1));
return (gea_body_fn_decl_f7_40((gea::float64Product((0.1) * v2)), (0.1), (150)));
}
double gea_body_fn_decl_f3_471(long long gea_arg_0) {
long long b0;
double b1;
double v4;
b0 = gea_arg_0;
b1 = (gea_body_fn_decl_f7_40((b0), (0.1), (150)));
v4 = gea::host::Math::detail::log_invoke(nullptr, static_cast<double>(((b1) / (0.1))));
return (gea_body_fn_decl_f7_16((v4 / (gea_global_decl_f3_394))));
}
double gea_body_fn_decl_f3_502(double gea_arg_0) {
double v1;
double v2;
v1 = gea_body_fn_decl_f7_16((gea_arg_0));
v2 = gea::host::Math::detail::pow_invoke(nullptr, static_cast<double>((2500)), static_cast<double>(v1));
return (gea_body_fn_decl_f7_40((gea::float64Product((0.1) * v2)), (0.1), (250)));
}
double gea_body_fn_decl_f3_526(double gea_arg_0) {
double b0;
double v4;
b0 = (gea_body_fn_decl_f7_40((gea_arg_0), (0.1), (250)));
v4 = gea::host::Math::detail::log_invoke(nullptr, static_cast<double>(((b0) / (0.1))));
return (gea_body_fn_decl_f7_16((v4 / (gea_global_decl_f3_421))));
}
double gea_body_fn_decl_f3_557(double gea_arg_0) {
double v1;
v1 = gea_body_fn_decl_f7_16((gea_arg_0));
return (gea_body_fn_decl_f7_40(((-24) + (gea::float64Product(v1 * (36)))), (-24), (12)));
}
double gea_body_fn_decl_f3_579(long long gea_arg_0) {
long long b0;
double b1;
b0 = gea_arg_0;
b1 = (gea_body_fn_decl_f7_40((b0), (-24), (12)));
return (gea_body_fn_decl_f7_16((((b1) - (-24)) / (36))));
}
double gea_body_fn_decl_f3_607(double gea_arg_0) {
double v1;
v1 = gea_body_fn_decl_f7_16((gea_arg_0));
return (gea_body_fn_decl_f7_40(((0.01) + (gea::float64Product(v1 * (0.99)))), (0.01), (1)));
}
double gea_body_fn_decl_f3_629(double gea_arg_0) {
double v1;
v1 = gea_body_fn_decl_f7_40((gea_arg_0), (0.01), (1));
return (gea_body_fn_decl_f7_16(((v1 - (0.01)) / (0.99))));
}
double gea_body_fn_decl_f3_671(double gea_arg_0) {
double v1;
v1 = gea_body_fn_decl_f7_16((gea_arg_0));
return ((0.5) + (gea::float64Product(v1 * (0.25))));
}
std::string gea_body_fn_decl_f3_1123(double gea_arg_0) {
std::string v0;
bool b0;
double b1;
double b2;
double b3;
double b4;
b0 = ((gea_arg_0) < (-(0.05)));
b1 = (std::fabs(static_cast<double>((gea_arg_0))));
b2 = (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (10))))));
b3 = (gea::host::Math::detail::floor_invoke(nullptr, static_cast<double>(((b2) / (10)))));
b4 = ((b2) - (gea::float64Product((b3) * (10))));
if (!(b0)) goto block2;
gea::detail::assignString(v0, (gea::concatStrings({("-"), gea::host::detail::NumberText(static_cast<double>((b3))), ("."), gea::host::detail::NumberText(static_cast<double>((b4)))})));
goto block3;
block2:
gea::detail::assignString(v0, (gea::concatStrings({gea::host::detail::NumberText(static_cast<double>((b3))), ("."), gea::host::detail::NumberText(static_cast<double>((b4)))})));
block3:
return v0;
}
std::string gea_body_fn_decl_f3_1205(double gea_arg_0) {
double b0;
b0 = (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_arg_0) * (10))))));
if (!((b0) == (0))) goto block3;
return ("0.0 dB");
block3:
{
std::string v0;
if (!((b0) > (0))) goto block5;
gea::detail::assignString(v0, ("+"));
goto block6;
block5:
gea::detail::assignString(v0, ("-"));
block6:
{
std::string b1;
double b2;
double b3;
gea::detail::assignString(b1, std::move(v0));
b2 = (std::fabs(static_cast<double>((b0))));
b3 = (gea::host::Math::detail::floor_invoke(nullptr, static_cast<double>(((b2) / (10)))));
return (gea::concatStrings({b1, gea::host::detail::NumberText(static_cast<double>((b3))), ("."), gea::host::detail::NumberText(static_cast<double>(((b2) - (gea::float64Product((b3) * (10)))))), (" dB")}));
}
}
}
std::string gea_body_fn_decl_f3_1289(double gea_arg_0) {

if (!((gea_arg_0) >= (100))) goto block3;
{
double v3;
v3 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_0)));
return (gea::concatStrings({gea::host::detail::NumberText(static_cast<double>(v3)), (" ms")}));
}
block3:
{
std::string v6;
v6 = gea_body_fn_decl_f3_1123((gea_arg_0));
return (gea::appendedStrings(std::move(v6), {(" ms")}));
}
}
double gea_body_fn_decl_f3_1328(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea_body_fn_decl_f3_629((0.72)));
}
double gea_body_fn_decl_f3_1345(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea_body_fn_decl_f3_471((2)));
}
double gea_body_fn_decl_f3_1352(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea_body_fn_decl_f3_526((4.5)));
}
double gea_body_fn_decl_f3_1359(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea_body_fn_decl_f3_579((0)));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1508(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1516(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1524(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1532(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1540(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((128)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1553(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((4)))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1577(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (128))))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1588(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (128))))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1599(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (128))))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1610(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (128))))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f3_1621(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((static_cast<long long>((32)) * (128))))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f3_1714(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
}
gea::Ref<gea_class_decl_f2_1577> gea_body_fn_decl_f3_1732(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea_global_decl_f2_1577.construct());
}
gea::Ref<gea_class_decl_f16_55> gea_body_fn_decl_f3_1745(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea_global_decl_f16_55.construct());
}
gea::Ref<gea_class_decl_f7_175> gea_body_fn_decl_f3_1753(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (gea_global_decl_f7_175.construct());
}
void gea_body_fn_decl_f3_1771(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_1978(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2369(gea_this, (0));
return;
}
void gea_body_fn_decl_f3_1805(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double b0;
b0 = (gea_body_fn_decl_f7_40((gea_arg_0), (30), (300)));
gea_this->internalBpm = (b0);
if (!((gea_this->hostSyncActive) == (0))) goto block3;
gea_this->effectiveBpm = (b0);
block3:
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
return;
}
double gea_body_fn_decl_f3_1850(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return (gea_body_fn_decl_f3_447((gea_this->attackNorm)));
}
double gea_body_fn_decl_f3_1861(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return (gea_body_fn_decl_f3_502((gea_this->releaseNorm)));
}
double gea_body_fn_decl_f3_1872(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return (gea_body_fn_decl_f3_557((gea_this->outputNorm)));
}
double gea_body_fn_decl_f3_1883(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return (gea_body_fn_decl_f3_607((gea_this->gate)));
}
double gea_body_fn_decl_f3_1894(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return (gea_body_fn_decl_f3_671((gea_this->swing)));
}
double gea_body_fn_decl_f3_1954(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {
long long v2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v2 = gea_body_fn_decl_f3_1905(gea_this, (gea_arg_0), (gea_arg_1));
return (v2 + (gea_arg_2));
}
void gea_body_fn_decl_f3_1978(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {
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
gea_body_fn_decl_f3_3957(gea_this, (0), (0), (b0), (b9), (b11), (1), (b8), (b7));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3957(gea_this, (0), (1), (b0), (b9), (b11), (1), (b8), (b7));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3957(gea_this, (1), (0), (b0), (b3), (b5), (1), (b2), (b1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3957(gea_this, (1), (1), (b0), (b3), (b5), (1), (b2), (b1));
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
gea_this->presetModified = (0);
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_this);
return;
}
void gea_body_fn_decl_f3_2477(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double b11;
long long b10;
double v6;
double v7;
double v8;
double v9;
double v10;
b11 = (gea::float64Product((gea_arg_0) * (128)));
b10 = (0);
v6 = b11;
v7 = b11;
v8 = b11;
v9 = b11;
v10 = b11;
block1:
if (!(((b10)) < 2LL)) goto block5;
{
long long b8;
long long v13;
b8 = (0);
v13 = b10;
block6:
if (((b8)) < 2LL) goto block8;
b10 = ((b10) + 1);
goto block1;
block8:
{
long long b9;
long long b0;
long long v20;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b9 = (gea_body_fn_decl_f3_1905(gea_this, v13, (b8)));
b0 = (0);
v20 = b9;
block11:
if (((b0)) < 32LL) goto block13;
b8 = ((b8) + 1);
goto block6;
block13:
{
bool v0;
long long b2;
long long b3;
long long b4;
long long b5;
double b6;
double b7;
bool v45;
b2 = (v20 + (b0));
b3 = (gea_this->undoEnabled->elementAt((v6 + (b2))));
b4 = (gea_this->undoTie->elementAt((v7 + (b2))));
b5 = (gea_this->undoRatchet->elementAt((v8 + (b2))));
b6 = (gea_this->undoLevel->elementAt((v9 + (b2))));
b7 = (gea_this->undoGate->elementAt((v10 + (b2))));
v45 = (gea_this->stepEnabled->elementIntegerAtIndex((b2))) != (b3);
if (!(v45)) goto block17;
v0 = v45;
goto block18;
block17:
v0 = ((gea_this->stepTie->elementIntegerAtIndex((b2))) != (b4));
block18:
{
bool v1;
if (!(v0)) goto block20;
v1 = v0;
goto block21;
block20:
v1 = ((gea_this->stepRatchet->elementIntegerAtIndex((b2))) != (b5));
block21:
{
bool v2;
if (!(v1)) goto block23;
v2 = v1;
goto block24;
block23:
{
double v58;
v58 = std::fabs(static_cast<double>(((gea_this->stepLevel->elementAtIndex((b2))) - (b6))));
v2 = (v58 > (0.000001));
}
block24:
{
bool v3;
if (!(v2)) goto block26;
v3 = v2;
goto block27;
block26:
{
double v64;
v64 = std::fabs(static_cast<double>(((gea_this->stepGateOverride->elementAtIndex((b2))) - (b7))));
v3 = (v64 > (0.000001));
}
block27:
{
bool b1;
b1 = v3;
if (b1) goto block28;
block12:
b0 = ((b0) + 1);
goto block11;
block28:
gea_this->stepEnabled->setElementIntegerAtIndex((b2), (b3));
gea_this->stepTie->setElementIntegerAtIndex((b2), (b4));
gea_this->stepRatchet->setElementIntegerAtIndex((b2), (b5));
gea_this->stepLevel->setElementAtIndex((b2), (b6));
gea_this->stepGateOverride->setElementAtIndex((b2), (b7));
if (!(static_cast<bool>(gea_this->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_317(gea_this->events, (b10), (b8), (b0), (b3), (b4), (b5), (b6), (b7));
goto block12;
}
}
}
}
}
}
}
block5:
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_this);
return;
}
void gea_body_fn_decl_f3_2832(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {
double b0;
b0 = (gea::remainder(((gea_this->undoCursor) + (1)), (32)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2369(gea_this, (b0));
gea_this->undoCursor = (b0);
if (!(gea::integerBoundGreater((gea_this->undoDepth)) < (static_cast<long long>((32)) - (1)))) goto block3;
gea_this->undoDepth = ((gea_this->undoDepth) + (1));
block3:
gea_this->redoDepth = (0);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_this);
return;
}
void gea_body_fn_decl_f3_2894(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2369(gea_this, (gea_this->undoCursor));
return;
}
bool gea_body_fn_decl_f3_2907(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

if (!((gea_this->undoDepth) <= (0))) goto block3;
return (false);
block3:
{
double b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2369(gea_this, (gea_this->undoCursor));
b0 = (gea::remainder((((gea_this->undoCursor) - (1)) + (32)), (32)));
gea_this->undoCursor = (b0);
gea_this->undoDepth = ((gea_this->undoDepth) - (1));
if (!(gea::integerBoundGreater((gea_this->redoDepth)) < (static_cast<long long>((32)) - (1)))) goto block6;
gea_this->redoDepth = ((gea_this->redoDepth) + (1));
block6:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2477(gea_this, (b0));
return (true);
}
}
bool gea_body_fn_decl_f3_2986(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

if (!((gea_this->redoDepth) <= (0))) goto block3;
return (false);
block3:
{
double b0;
b0 = (gea::remainder(((gea_this->undoCursor) + (1)), (32)));
gea_this->undoCursor = (b0);
gea_this->redoDepth = ((gea_this->redoDepth) - (1));
if (!(gea::integerBoundGreater((gea_this->undoDepth)) < (static_cast<long long>((32)) - (1)))) goto block6;
gea_this->undoDepth = ((gea_this->undoDepth) + (1));
block6:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2477(gea_this, (b0));
return (true);
}
}
double gea_body_fn_decl_f3_3075(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {

if (!((gea_this->syncEnabled) != (0))) goto block3;
return (-(1));
block3:
{
bool v0;
double b0;
bool v10;
b0 = ((gea_arg_0) - (gea_this->tapLastMs));
v10 = (b0) > (2000);
if (!(v10)) goto block5;
v0 = v10;
goto block6;
block5:
v0 = ((b0) <= (80));
block6:
if (v0) goto block10;
{
bool v1;
v1 = ((gea_this->tapCount) == (0));
if (v1) goto block10;
if (!((gea_this->tapCount) < (4))) goto block14;
gea_this->tapTimesMs->setElement((gea_this->tapCount), (gea_arg_0));
gea_this->tapCount = ((gea_this->tapCount) + (1));
goto block15;
block14:
gea_this->tapTimesMs->setElementAtIndex(0, (gea_this->tapTimesMs->elementAtIndex(1)));
gea_this->tapTimesMs->setElementAtIndex(1, (gea_this->tapTimesMs->elementAtIndex(2)));
gea_this->tapTimesMs->setElementAtIndex(2, (gea_this->tapTimesMs->elementAtIndex(3)));
gea_this->tapTimesMs->setElementAtIndex(3, (gea_arg_0));
block15:
{
double b1;
double b2;
gea_this->tapLastMs = (gea_arg_0);
b1 = ((gea_this->tapTimesMs->elementAt(((gea_this->tapCount) - (1)))) - (gea_this->tapTimesMs->elementAtIndex(0)));
b2 = ((gea_this->tapCount) - (1));
if ((b1) <= (0)) goto block19;
{
bool v2;
v2 = ((b2) <= (0));
if (v2) goto block19;
{
double b3;
double v42;
double v44;
double b4;
b3 = ((60000) / ((b1) / (b2)));
v42 = gea_body_fn_decl_f7_40((b3), (30), (300));
v44 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product(v42 * (10)))));
b4 = (v44 / (10));
gea_this->internalBpm = (b4);
if (!((gea_this->hostSyncActive) == (0))) goto block24;
gea_this->effectiveBpm = (b4);
block24:
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
return (b4);
}
}
block19:
return (-(1));
}
}
block10:
gea_this->tapTimesMs->setElementAtIndex(0, (gea_arg_0));
gea_this->tapCount = (1);
gea_this->tapLastMs = (gea_arg_0);
return (-(1));
}
}
void gea_body_fn_decl_f3_3352(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_208(gea_this->dirtyRegion, (1080), (620));
return;
}
void gea_body_fn_decl_f3_3380(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_261(gea_this->dirtyRegion, (0), (0), (1080), (static_cast<long long>((64)) + (2)));
return;
}
void gea_body_fn_decl_f3_3413(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_261(gea_this->dirtyRegion, (0), (static_cast<long long>((74)) - (2)), (1080), (static_cast<long long>((184)) + (4)));
return;
}
void gea_body_fn_decl_f3_3469(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_261(gea_this->dirtyRegion, (static_cast<long long>((16)) - (2)), (static_cast<long long>((268)) - (2)), (static_cast<long long>((1048)) + (4)), (static_cast<long long>((96)) + (4)));
return;
}
void gea_body_fn_decl_f3_3511(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_261(gea_this->dirtyRegion, (static_cast<long long>((16)) - (2)), (static_cast<long long>((374)) - (2)), (static_cast<long long>((1048)) + (4)), (static_cast<long long>((200)) + (4)));
return;
}
void gea_body_fn_decl_f3_3553(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_261(gea_this->dirtyRegion, (static_cast<long long>((16)) - (2)), (static_cast<long long>((582)) - (2)), (static_cast<long long>((1048)) + (4)), (static_cast<long long>((32)) + (4)));
return;
}
void gea_body_fn_decl_f3_3595(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

gea_this->dirty = (1);
gea_this->revision = ((gea_this->revision) + (1));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_261(gea_this->dirtyRegion, (static_cast<long long>((16)) - (2)), (static_cast<long long>((268)) - (2)), (static_cast<long long>((1048)) + (4)), (static_cast<long long>((96)) + (4)));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_261(gea_this->dirtyRegion, (static_cast<long long>((32)) - (10)), (static_cast<long long>((414)) - (6)), (static_cast<long long>((1008)) + (20)), (static_cast<long long>((144)) + (14)));
if (!(static_cast<bool>(gea_this->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_261(gea_this->dirtyRegion, (static_cast<long long>((16)) - (2)), (static_cast<long long>((582)) - (2)), (static_cast<long long>((1048)) + (4)), (static_cast<long long>((32)) + (4)));
return;
}
void gea_body_fn_decl_f3_3693(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
return;
}
void gea_body_fn_decl_f3_3710(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

if (!((gea_this->presetModified) == (0))) goto block3;
gea_this->presetModified = (1);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_this);
block3:
return;
}
void gea_body_fn_decl_f3_3735(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {
double b0;
long long b1;
long long b2;
double v5;
long long v6;
long long v7;
double v8;
double v9;
double v10;
double v11;
double v12;
double v13;
double v14;
b0 = (gea_this->selectedBank);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f3_1905(gea_this, (b0), (0)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_1905(gea_this, (b0), (1)));
if (!(static_cast<bool>(gea_this->envelopeCache))) gea::host::throwGetPropertyOfNullish<void>();
v5 = gea_this->envelopeRevision;
v6 = b1;
v7 = b2;
v8 = gea_this->activeLength;
v9 = gea_body_fn_decl_f3_1784(gea_this);
v10 = gea_this->divisionIndex;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v11 = gea_body_fn_decl_f3_1894(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v12 = gea_body_fn_decl_f3_1883(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v13 = gea_body_fn_decl_f3_1850(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v14 = gea_body_fn_decl_f3_1861(gea_this);
gea_body_fn_decl_f2_1642_stable_borrow(gea_this->envelopeCache, v5, static_cast<gea::Ref<gea::TypedArray<uint8_t>>>(gea_this->stepEnabled), static_cast<gea::Ref<gea::TypedArray<uint8_t>>>(gea_this->stepTie), static_cast<gea::Ref<gea::TypedArray<uint8_t>>>(gea_this->stepRatchet), static_cast<gea::Ref<gea::TypedArray<double>>>(gea_this->stepLevel), static_cast<gea::Ref<gea::TypedArray<double>>>(gea_this->stepGateOverride), v6, v7, v8, v9, v10, v11, v12, v13, v14, (gea_this->shapeId), (gea_this->depth), (gea_this->stereoMode), (gea_this->stereoOffset));
return;
}
void gea_body_fn_decl_f3_3840(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double v2;
double b0;
v2 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_0)));
b0 = (gea_body_fn_decl_f7_40(v2, (1), (32)));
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
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_this);
return;
}
void gea_body_fn_decl_f3_3957(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7) {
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
double b4;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f3_1954(gea_this, (gea_arg_0), (b0), (b1)));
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
b8 = (gea_body_fn_decl_f7_16((gea_arg_6)));
if (!((gea_arg_7) < (0))) goto block26;
v7 = (-(1));
goto block27;
block26:
{
double v42;
v42 = gea_body_fn_decl_f7_40((gea_arg_7), (0.01), (1));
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
v53 = (gea_this->stepEnabled->elementAt((b4))) == (b5);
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
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_this);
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
long long gea_body_fn_decl_f3_4248(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {

if ((gea_arg_2) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_2) >= (32));
if (v0) goto block4;
{
double v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f3_1954(gea_this, (gea_arg_0), (gea_arg_1), (gea_arg_2));
return (gea_this->stepEnabled->elementAt(v8));
}
}
block4:
return (0);
}
long long gea_body_fn_decl_f3_4287(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {

if ((gea_arg_2) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_2) >= (32));
if (v0) goto block4;
{
double v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f3_1954(gea_this, (gea_arg_0), (gea_arg_1), (gea_arg_2));
return (gea_this->stepTie->elementAt(v8));
}
}
block4:
return (0);
}
long long gea_body_fn_decl_f3_4326(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {

if ((gea_arg_2) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_2) >= (32));
if (v0) goto block4;
{
double v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f3_1954(gea_this, (gea_arg_0), (gea_arg_1), (gea_arg_2));
return (gea_this->stepRatchet->elementAt(v8));
}
}
block4:
return (1);
}
double gea_body_fn_decl_f3_4365(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {

if ((gea_arg_2) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_2) >= (32));
if (v0) goto block4;
{
double v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f3_1954(gea_this, (gea_arg_0), (gea_arg_1), (gea_arg_2));
return (gea_this->stepLevel->elementAt(v8));
}
}
block4:
return (1);
}
double gea_body_fn_decl_f3_4404(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {

if ((gea_arg_2) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_2) >= (32));
if (v0) goto block4;
{
double v8;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f3_1954(gea_this, (gea_arg_0), (gea_arg_1), (gea_arg_2));
return (gea_this->stepGateOverride->elementAt(v8));
}
}
block4:
return (-(1));
}
long long gea_body_fn_decl_f3_4444(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double v0;
double v1;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f3_3938(gea_this);
return (gea_body_fn_decl_f3_4248(gea_this, v0, v1, (gea_arg_0)));
}
long long gea_body_fn_decl_f3_4465(const gea::Ref<gea_class_decl_f3_1320>& gea_this, long long gea_arg_0) {
long long b0;
double b1;
double b2;
long long v6;
b0 = gea_arg_0;
b1 = (gea_this->selectedBank);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_3938(gea_this));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f3_4248(gea_this, (b1), (b2), (b0));
if (!((v6) == 0LL)) goto block3;
return (0);
block3:
{
long long v0;
double v11;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v11 = gea_body_fn_decl_f3_4365(gea_this, (b1), (b2), (b0));
if (!(v11 >= (0.94))) goto block5;
v0 = (2);
goto block6;
block5:
v0 = (1);
block6:
return v0;
}
}
long long gea_body_fn_decl_f3_4517(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double v0;
double v1;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f3_3938(gea_this);
return (gea_body_fn_decl_f3_4287(gea_this, v0, v1, (gea_arg_0)));
}
long long gea_body_fn_decl_f3_4538(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double v0;
double v1;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f3_3938(gea_this);
return (gea_body_fn_decl_f3_4326(gea_this, v0, v1, (gea_arg_0)));
}
double gea_body_fn_decl_f3_4559(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double v0;
double v1;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f3_3938(gea_this);
return (gea_body_fn_decl_f3_4365(gea_this, v0, v1, (gea_arg_0)));
}
double gea_body_fn_decl_f3_4580(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double v0;
double v1;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v0 = gea_this->selectedBank;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v1 = gea_body_fn_decl_f3_3938(gea_this);
return (gea_body_fn_decl_f3_4404(gea_this, v0, v1, (gea_arg_0)));
}
long long gea_body_fn_decl_f3_4601(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double b0;
double b1;
long long v7;
b0 = (gea_this->selectedBank);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f3_3938(gea_this));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v7 = gea_body_fn_decl_f3_4248(gea_this, (b0), (b1), (gea_arg_0));
if (!((v7) == 0LL)) goto block3;
return (0);
block3:
{
long long v1;
double b2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_4404(gea_this, (b0), (b1), (gea_arg_0)));
if (!((b2) >= (0))) goto block8;
{
bool v0;
v0 = ((b2) <= (0.4));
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
double gea_body_fn_decl_f3_4664(const gea::Ref<gea_class_decl_f3_1320>& , long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return (1);
block3:
if (!(((b0)) == 1LL)) goto block6;
return (gea_body_fn_decl_f3_629((0.72)));
block6:
if (!(((b0)) == 2LL)) goto block9;
return (1);
block9:
if (!(((b0)) == 3LL)) goto block12;
return (0);
block12:
if (!(((b0)) == 4LL)) goto block15;
return (gea_body_fn_decl_f3_471((2)));
block15:
if (!(((b0)) == 5LL)) goto block18;
return (gea_body_fn_decl_f3_526((4.5)));
block18:
if (!(((b0)) == 6LL)) goto block21;
return (gea_body_fn_decl_f3_579((0)));
block21:
return (0);
}
void gea_body_fn_decl_f3_4804(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0, double gea_arg_1) {
double b0;
bool b1;
b0 = (gea_body_fn_decl_f7_16((gea_arg_1)));
b1 = (false);
if (!((gea_arg_0) == (0))) goto block2;
{
double v7;
v7 = std::fabs(static_cast<double>(((gea_this->depth) - (b0))));
if (!(v7 < (0.000001))) goto block5;
return;
block5:
gea_this->depth = (b0);
b1 = (true);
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
b1 = (true);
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
b1 = (true);
goto block6;
}
block20:
if (!((gea_arg_0) == (4))) goto block26;
{
double v39;
v39 = std::fabs(static_cast<double>(((gea_this->attackNorm) - (b0))));
if (!(v39 < (0.000001))) goto block29;
return;
block29:
gea_this->attackNorm = (b0);
b1 = (true);
goto block6;
}
block26:
if (!((gea_arg_0) == (5))) goto block32;
{
double v47;
v47 = std::fabs(static_cast<double>(((gea_this->releaseNorm) - (b0))));
if (!(v47 < (0.000001))) goto block35;
return;
block35:
gea_this->releaseNorm = (b0);
b1 = (true);
goto block6;
}
block32:
if (!((gea_arg_0) == (6))) goto block38;
{
double v55;
v55 = std::fabs(static_cast<double>(((gea_this->outputNorm) - (b0))));
if (!(v55 < (0.000001))) goto block41;
return;
block41:
gea_this->outputNorm = (b0);
goto block6;
}
block38:
return;
block6:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
if (!(b1)) goto block45;
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
block45:
return;
}
std::string gea_body_fn_decl_f3_5174(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
{
double v4;
v4 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_this->depth) * (100)))));
return (gea::concatStrings({gea::host::detail::NumberText(static_cast<double>(v4)), ("%")}));
}
block3:
if (!((gea_arg_0) == (1))) goto block6;
{
double v8;
double v10;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_body_fn_decl_f3_1883(gea_this);
v10 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product(v8 * (100)))));
return (gea::concatStrings({gea::host::detail::NumberText(static_cast<double>(v10)), ("%")}));
}
block6:
if (!((gea_arg_0) == (2))) goto block9;
{
double v16;
v16 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_this->mix) * (100)))));
return (gea::concatStrings({gea::host::detail::NumberText(static_cast<double>(v16)), ("%")}));
}
block9:
if (!((gea_arg_0) == (3))) goto block12;
{
double v22;
v22 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_this->swing) * (100)))));
return (gea::concatStrings({gea::host::detail::NumberText(static_cast<double>(v22)), ("%")}));
}
block12:
if (!((gea_arg_0) == (4))) goto block15;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f3_1289((gea_body_fn_decl_f3_1850(gea_this))));
block15:
if (!((gea_arg_0) == (5))) goto block18;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f3_1289((gea_body_fn_decl_f3_1861(gea_this))));
block18:
if (!((gea_arg_0) == (6))) goto block21;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f3_1205((gea_body_fn_decl_f3_1872(gea_this))));
block21:
return ("0%");
}
void gea_body_fn_decl_f3_5360(const gea::Ref<gea_class_decl_f3_1320>& gea_this, long long gea_arg_0, double gea_arg_1) {
long long b0;
double b1;
b0 = gea_arg_0;
b1 = (gea_body_fn_decl_f7_16((gea_arg_1)));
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
gea_body_fn_decl_f3_3380(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
goto block9;
}
}
block2:
if (!(((b0)) == 102LL)) goto block11;
{
double b3;
double v23;
b3 = ((30) + (gea::float64Product((b1) * (270))));
v23 = std::fabs(static_cast<double>(((gea_this->internalBpm) - (b3))));
if (!(v23 > (0.0001))) goto block9;
gea_this->internalBpm = (b3);
if (!((gea_this->hostSyncActive) == (0))) goto block17;
gea_this->effectiveBpm = (b3);
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
block17:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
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
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
block29:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
goto block9;
}
}
block20:
if (!(((b0)) == 103LL)) goto block32;
{
double v49;
double b5;
v49 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((14)) - (1))))));
b5 = (gea_body_fn_decl_f7_40(v49, (0), (static_cast<long long>((14)) - (1))));
if (!((gea_this->divisionIndex) != (b5))) goto block9;
gea_this->divisionIndex = (b5);
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
goto block9;
}
block32:
if (!(((b0)) == 104LL)) goto block38;
{
double v64;
double b6;
v64 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>(((1) + (gea::float64Product((b1) * (static_cast<long long>((32)) - (1)))))));
b6 = (gea_body_fn_decl_f7_40(v64, (1), (32)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3840(gea_this, (b6));
goto block9;
}
block38:
if (!(((b0)) == 105LL)) goto block41;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_this, (1), (b1));
goto block9;
block41:
if (!(((b0)) == 106LL)) goto block44;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_this, (4), (b1));
goto block9;
block44:
if (!(((b0)) == 107LL)) goto block47;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_this, (5), (b1));
goto block9;
block47:
if (!(((b0)) == 108LL)) goto block50;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_this, (0), (b1));
goto block9;
block50:
if (!(((b0)) == 109LL)) goto block53;
{
double v84;
double b7;
v84 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((4)) - (1))))));
b7 = (gea_body_fn_decl_f7_40(v84, (0), (static_cast<long long>((4)) - (1))));
if (!((gea_this->shapeId) != (b7))) goto block9;
gea_this->shapeId = (b7);
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
goto block9;
}
block53:
if (!(((b0)) == 110LL)) goto block59;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_this, (3), (b1));
goto block9;
block59:
if (!(((b0)) == 111LL)) goto block62;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_this, (2), (b1));
goto block9;
block62:
if (!(((b0)) == 112LL)) goto block65;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_this, (6), (b1));
goto block9;
block65:
if (!(((b0)) == 113LL)) goto block68;
{
double v107;
double b8;
v107 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((4)) - (1))))));
b8 = (gea_body_fn_decl_f7_40(v107, (0), (static_cast<long long>((4)) - (1))));
if (!((gea_this->stereoMode) != (b8))) goto block9;
gea_this->stereoMode = (b8);
if (!((b8) != (3))) goto block74;
gea_this->editingChannel = (0);
block74:
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_this);
goto block9;
}
block68:
if (!(((b0)) == 114LL)) goto block77;
{
double v123;
double b9;
v123 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((32)) - (1))))));
b9 = (gea_body_fn_decl_f7_40(v123, (0), (static_cast<long long>((32)) - (1))));
if (!((gea_this->stereoOffset) != (b9))) goto block9;
gea_this->stereoOffset = (b9);
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
goto block9;
}
block77:
if (!(((b0)) == 115LL)) goto block83;
{
long long v2;
if (!((b1) >= (0.5))) goto block85;
v2 = (1);
goto block86;
block85:
v2 = (0);
block86:
{
long long b10;
b10 = v2;
if (!((gea_this->selectedBank) != (b10))) goto block9;
gea_this->selectedBank = (b10);
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_this);
goto block9;
}
}
block83:
if (!(((b0)) == 116LL)) goto block92;
{
double v147;
double b11;
v147 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((6)) - (1))))));
b11 = (gea_body_fn_decl_f7_40(v147, (0), (static_cast<long long>((6)) - (1))));
if (!((gea_this->chainMode) != (b11))) goto block9;
gea_this->chainMode = (b11);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_this);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_this);
goto block9;
}
block92:
if (!(((b0)) == 117LL)) goto block98;
{
long long v3;
if (!((b1) >= (0.5))) goto block100;
v3 = (1);
goto block101;
block100:
v3 = (0);
block101:
{
long long b12;
b12 = v3;
if (!((gea_this->quantize) != (b12))) goto block9;
gea_this->quantize = (b12);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_this);
goto block9;
}
}
block98:
if (!(((b0)) == 118LL)) goto block9;
{
double v167;
double b13;
v167 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b1) * (static_cast<long long>((16)) - (1))))));
b13 = (gea_body_fn_decl_f7_40(v167, (0), (static_cast<long long>((16)) - (1))));
if ((gea_this->presetIndex) != (b13)) goto block112;
{
bool v4;
v4 = ((gea_this->presetModified) != (0));
if (!(v4)) goto block9;
}
block112:
gea_this->presetIndex = (b13);
gea_this->presetModified = (0);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_this);
}
block9:
return;
}
void gea_body_fn_decl_f3_6166(const gea::Ref<gea_class_decl_f3_1320>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9) {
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
b6 = (gea_body_fn_decl_f7_16((gea_arg_1)));
b7 = (gea_body_fn_decl_f7_16((gea_arg_2)));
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
b12 = (gea_body_fn_decl_f7_40((gea_arg_7), (30), (300)));
b13 = (gea_body_fn_decl_f7_16((gea_arg_8)));
b14 = (gea_body_fn_decl_f7_16((gea_arg_9)));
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
gea_this->envelopeRevision = ((gea_this->envelopeRevision) + (1));
block30:
if (!((gea_this->isPlaying) != (b11))) goto block33;
gea_this->isPlaying = (b11);
b16 = (true);
b17 = (true);
block33:
{
bool v8;
bool v63;
v63 = (gea_this->playheadStep) != (b5);
if (!(v63)) goto block35;
v8 = v63;
goto block36;
block35:
{
double v67;
v67 = std::fabs(static_cast<double>(((gea_this->stepPhase) - (b6))));
v8 = (v67 > (0.015));
}
block36:
{
bool v9;
if (!(v8)) goto block38;
v9 = v8;
goto block39;
block38:
{
double v72;
v72 = std::fabs(static_cast<double>(((gea_this->cycleProgress) - (b7))));
v9 = (v72 > (0.008));
}
block39:
{
bool v10;
if (!(v9)) goto block41;
v10 = v9;
goto block42;
block41:
{
double v77;
v77 = std::fabs(static_cast<double>(((gea_this->envL) - (b13))));
v10 = (v77 > (0.015));
}
block42:
if (v10) goto block46;
{
bool v11;
double v82;
v82 = std::fabs(static_cast<double>(((gea_this->envR) - (b14))));
v11 = (v82 > (0.015));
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
gea_body_fn_decl_f3_3380(gea_this);
block51:
if (!(b16)) goto block54;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_this);
block54:
if (!(b17)) goto block57;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3595(gea_this);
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
void gea_body_fn_decl_f1_129(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6) {
long long v0;
double v1;
long long b10;
long long b11;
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
b11 = (gea_body_fn_decl_f1_37((gea_arg_6)));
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
gea::Divisor gea_divisor_40;
double b3;
bool v68;
b0 = (0);
v49 = b11;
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
v63 = gea::remainderBy(((b0) + (1)), gea::preparedDivisor(gea_divisor_40, (b11)));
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
double gea_body_fn_decl_f1_437(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9) {
long long b0;
long long b1;
b0 = gea_arg_5;
b1 = (gea_body_fn_decl_f1_37((gea_arg_6)));
if ((gea_arg_7) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_7) >= (32));
if (v0) goto block4;
{
long long v1;
double b2;
double b3;
b2 = (0);
b3 = ((b0) + (gea_arg_7));
if (!((gea_arg_8) != (0))) goto block8;
v1 = (1);
goto block9;
block8:
v1 = (0);
block9:
{
long long b4;
b4 = v1;
gea_arg_0->setElement((b3), (b4));
if (!(((b4)) == 0LL)) goto block11;
gea_arg_1->setElement((b3), (0));
b2 = (gea_body_fn_decl_f1_72(gea_arg_9, (b2), (gea_arg_7)));
if (!(gea::integerBoundGreater((gea_arg_7)) < (b1))) goto block18;
{
double b5;
double b6;
b5 = (gea::remainder((((gea_arg_7) - (1)) + (b1)), (b1)));
b6 = ((b0) + (b5));
if (!(((gea_arg_1->elementAt((b6)))) != 0LL)) goto block18;
gea_arg_1->setElementIntegerAtIndex((b6), (0));
b2 = (gea_body_fn_decl_f1_72(gea_arg_9, (b2), (b5)));
goto block18;
}
block11:
b2 = (gea_body_fn_decl_f1_72(gea_arg_9, (b2), (gea_arg_7)));
block18:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b0), (b1));
return (b2);
}
}
}
block4:
return (0);
}
double gea_body_fn_decl_f1_798(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_5;
b1 = gea_arg_8;
b2 = (gea_body_fn_decl_f1_37((gea_arg_6)));
if ((gea_arg_7) < (0)) goto block4;
{
bool v0;
v0 = (gea::integerBoundLessEqual((gea_arg_7)) >= (b2));
if (v0) goto block4;
{
double b3;
double b4;
double b5;
double b6;
b3 = (0);
b4 = ((b0) + (gea_arg_7));
b5 = (gea::remainder(((gea_arg_7) + (1)), (b2)));
b6 = ((b0) + (b5));
if (!(((b1)) == 0LL)) goto block9;
gea_arg_1->setElement((b4), (0));
b3 = (gea_body_fn_decl_f1_72(gea_arg_9, (b3), (gea_arg_7)));
gea_body_fn_decl_f1_129(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, (b0), (b2));
return (b3);
block9:
gea_arg_0->setElement((b4), (1));
gea_arg_2->setElement((b4), (1));
gea_arg_1->setElement((b4), (1));
if (!((gea_arg_4->elementAt((b4))) >= (0))) goto block15;
{
bool v1;
v1 = ((gea_arg_4->elementAt((b4))) <= (0.4));
if (!(v1)) goto block15;
gea_arg_4->setElement((b4), (-(1)));
}
block15:
b3 = (gea_body_fn_decl_f1_72(gea_arg_9, (b3), (gea_arg_7)));
if (!((b5) != (gea_arg_7))) goto block18;
{
bool v2;
bool v48;
v48 = ((gea_arg_0->elementAt((b6)))) == 0LL;
if (!(v48)) goto block20;
v2 = v48;
goto block21;
block20:
v2 = (((gea_arg_2->elementIntegerAtIndex((b6)))) != 1LL);
block21:
{
bool b7;
b7 = v2;
gea_arg_0->setElementIntegerAtIndex((b6), (1));
gea_arg_2->setElementIntegerAtIndex((b6), (1));
if (!(b7)) goto block18;
b3 = (gea_body_fn_decl_f1_72(gea_arg_9, (b3), (b5)));
}
}
block18:
gea_body_fn_decl_f1_129(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, (b0), (b2));
return (b3);
}
}
block4:
return (0);
}
double gea_body_fn_decl_f1_1042(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_5;
b1 = gea_arg_8;
b2 = (gea_body_fn_decl_f1_37((gea_arg_6)));
if ((gea_arg_7) < (0)) goto block4;
{
bool v0;
v0 = (gea::integerBoundLessEqual((gea_arg_7)) >= (b2));
if (v0) goto block4;
{
double b3;
b3 = ((b0) + (gea_arg_7));
if (!(((b1)) != 0LL)) goto block8;
gea_arg_0->setElement((b3), (1));
gea_arg_1->setElement((b3), (0));
gea_arg_4->setElement((b3), (0.25));
goto block9;
block8:
if (!((gea_arg_4->elementAt((b3))) >= (0))) goto block9;
{
bool v1;
v1 = ((gea_arg_4->elementAt((b3))) <= (0.4));
if (!(v1)) goto block9;
gea_arg_4->setElement((b3), (-(1)));
}
block9:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b0), (b2));
return (gea_body_fn_decl_f1_72(std::move(gea_arg_9), (0), (gea_arg_7)));
}
}
block4:
return (0);
}
double gea_body_fn_decl_f1_1179(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7, long long gea_arg_8, const gea::Ref<gea::TypedArray<int32_t>>& gea_arg_9) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_5;
b1 = gea_arg_8;
b2 = (gea_body_fn_decl_f1_37((gea_arg_6)));
if ((gea_arg_7) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_7) >= (32));
if (v0) goto block4;
{
double v9;
long long b3;
v9 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((b1)));
b3 = (gea::bitwiseOr(v9, (0)));
if (!(((b3)) < 1LL)) goto block8;
b3 = (1);
goto block9;
block8:
if (!(((b3)) > 4LL)) goto block9;
b3 = (4);
block9:
{
double b4;
double b5;
b4 = (0);
b5 = ((b0) + (gea_arg_7));
gea_arg_2->setElement((b5), (b3));
if (!(((b3)) > 1LL)) goto block15;
gea_arg_1->setElement((b5), (0));
block15:
b4 = (gea_body_fn_decl_f1_72(gea_arg_9, (b4), (gea_arg_7)));
if (!(((b3)) > 1LL)) goto block21;
{
bool v1;
v1 = (gea::integerBoundGreater((gea_arg_7)) < (b2));
if (!(v1)) goto block21;
{
double b6;
double b7;
b6 = (gea::remainder((((gea_arg_7) - (1)) + (b2)), (b2)));
b7 = ((b0) + (b6));
if (!(((gea_arg_1->elementAt((b7)))) != 0LL)) goto block21;
gea_arg_1->setElementIntegerAtIndex((b7), (0));
b4 = (gea_body_fn_decl_f1_72(gea_arg_9, (b4), (b6)));
}
}
block21:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b0), (b2));
return (b4);
}
}
}
block4:
return (0);
}
long long gea_body_fn_decl_f4_187(double gea_arg_0) {
long long v0;
double v3;
long long b0;
v3 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea_arg_0)));
b0 = (gea::bitwiseOr(v3, (0)));
if (!(((b0)) < 1LL)) goto block2;
v0 = (1);
goto block3;
block2:
{
long long v1;
if (!(((b0)) > 32LL)) goto block5;
v1 = (32);
goto block6;
block5:
v1 = (b0);
block6:
v0 = v1;
}
block3:
return v0;
}
void gea_body_fn_decl_f4_224(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6) {
long long b2;
long long b3;
long long b0;
long long v2;
long long v3;
long long v4;
uint8_t* gea_dense_0;
std::size_t gea_dense_extent_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
uint8_t* gea_dense_2;
std::size_t gea_dense_extent_2;
double* gea_dense_3;
std::size_t gea_dense_extent_3;
double* gea_dense_4;
std::size_t gea_dense_extent_4;
bool gea_dense_ok_0;
long long b1;
b2 = gea_arg_5;
b3 = (gea_body_fn_decl_f4_187((gea_arg_6)));
b0 = (0);
v2 = b3;
v3 = b2;
v4 = -(1);
gea_dense_extent_0 = gea_arg_0->size();
gea_dense_0 = gea_dense_extent_0 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_extent_1 = gea_arg_1->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_extent_2 = gea_arg_2->size();
gea_dense_2 = gea_dense_extent_2 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_extent_3 = gea_arg_3->size();
gea_dense_3 = gea_dense_extent_3 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_extent_4 = gea_arg_4->size();
gea_dense_4 = gea_dense_extent_4 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_0 = true;
block1:
if (!((b0) < v2)) goto block5;
b1 = (v3 + (b0));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_0)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b1)), (0)); else gea_arg_0->setElementIntegerAtIndex((b1), (0));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b1)), (0)); else gea_arg_1->setElementIntegerAtIndex((b1), (0));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_2)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b1)), (1)); else gea_arg_2->setElementIntegerAtIndex((b1), (1));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_3)) gea::TypedArray<double>::writeInBounds(gea_dense_3, static_cast<std::size_t>((b1)), (0.85)); else gea_arg_3->setElementAtIndex((b1), (0.85));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_4)) gea::TypedArray<double>::writeIntegerInBounds(gea_dense_4, static_cast<std::size_t>((b1)), v4); else gea_arg_4->setElementIntegerAtIndex((b1), v4);
b0 = ((b0) + 1);
goto block1;
block5:
return;
}
void gea_body_fn_decl_f4_318(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6) {
double v0;
long long b2;
long long b3;
long long b0;
long long v3;
long long v4;
long long v5;
uint8_t* gea_dense_0;
std::size_t gea_dense_extent_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
uint8_t* gea_dense_2;
std::size_t gea_dense_extent_2;
double* gea_dense_3;
std::size_t gea_dense_extent_3;
double* gea_dense_4;
std::size_t gea_dense_extent_4;
bool gea_dense_ok_0;
long long b1;
long long v13;
b2 = gea_arg_5;
b3 = (gea_body_fn_decl_f4_187((gea_arg_6)));
b0 = (0);
v3 = b3;
v4 = b2;
v5 = -(1);
gea_dense_extent_0 = gea_arg_0->size();
gea_dense_0 = gea_dense_extent_0 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_extent_1 = gea_arg_1->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_extent_2 = gea_arg_2->size();
gea_dense_2 = gea_dense_extent_2 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_extent_3 = gea_arg_3->size();
gea_dense_3 = gea_dense_extent_3 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_extent_4 = gea_arg_4->size();
gea_dense_4 = gea_dense_extent_4 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_0 = true;
block1:
if (!((b0) < v3)) goto block5;
b1 = (v4 + (b0));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_0)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b1)), (1)); else gea_arg_0->setElementIntegerAtIndex((b1), (1));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b1)), (0)); else gea_arg_1->setElementIntegerAtIndex((b1), (0));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_2)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b1)), (1)); else gea_arg_2->setElementIntegerAtIndex((b1), (1));
v13 = b1;
if (!(((gea::integerRemainder((b0), (4)))) == 0LL)) goto block7;
v0 = (1);
goto block8;
block7:
v0 = (0.85);
block8:
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>(v13) < gea_dense_extent_3)) gea::TypedArray<double>::writeInBounds(gea_dense_3, static_cast<std::size_t>(v13), v0); else gea_arg_3->setElementAtIndex(v13, v0);
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_4)) gea::TypedArray<double>::writeIntegerInBounds(gea_dense_4, static_cast<std::size_t>((b1)), v5); else gea_arg_4->setElementIntegerAtIndex((b1), v5);
b0 = ((b0) + 1);
goto block1;
block5:
return;
}
void gea_body_fn_decl_f4_424(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6) {
long long v0;
long long b2;
long long b3;
long long b0;
long long v3;
long long v4;
uint8_t* gea_dense_0;
std::size_t gea_dense_extent_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
bool gea_dense_ok_0;
long long b1;
long long v9;
b2 = gea_arg_5;
b3 = (gea_body_fn_decl_f4_187((gea_arg_6)));
b0 = (0);
v3 = b3;
v4 = b2;
gea_dense_extent_0 = gea_arg_0->size();
gea_dense_0 = gea_dense_extent_0 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_extent_1 = gea_arg_1->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_ok_0 = true;
block1:
if (!((b0) < v3)) goto block5;
b1 = (v4 + (b0));
v9 = b1;
if (!((((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b1)))))) != 0LL)) goto block7;
v0 = (0);
goto block8;
block7:
v0 = (1);
block8:
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>(v9) < gea_dense_extent_0)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_0, static_cast<std::size_t>(v9), v0); else gea_arg_0->setElementIntegerAtIndex(v9, v0);
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b1)), (0)); else gea_arg_1->setElementIntegerAtIndex((b1), (0));
b0 = ((b0) + 1);
goto block1;
block5:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b2), (b3));
return;
}
void gea_body_fn_decl_f4_516(gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7) {
long long b10;
long long b11;
long long b12;
b10 = gea_arg_5;
b11 = gea_arg_7;
b12 = (gea_body_fn_decl_f4_187((gea_arg_6)));
if (!(((b12)) <= 1LL)) goto block3;
return;
block3:
{
double v6;
gea::Divisor gea_divisor_4;
double b13;
v6 = gea::remainderBy((b11), gea::preparedDivisor(gea_divisor_4, (b12)));
b13 = (gea::remainder((v6 + (b12)), (b12)));
if (!((b13) == (0))) goto block6;
return;
block6:
{
gea::Ref<gea::TypedArray<uint8_t>> b5;
gea::Ref<gea::TypedArray<uint8_t>> b6;
gea::Ref<gea::TypedArray<uint8_t>> b7;
gea::Ref<gea::TypedArray<double>> b8;
gea::Ref<gea::TypedArray<double>> b9;
long long b2;
long long v18;
double v19;
long long v20;
long long v21;
long long v22;
uint8_t* gea_dense_10;
std::size_t gea_dense_extent_10;
uint8_t* gea_dense_11;
uint8_t* gea_dense_12;
std::size_t gea_dense_extent_12;
uint8_t* gea_dense_13;
uint8_t* gea_dense_14;
std::size_t gea_dense_extent_14;
uint8_t* gea_dense_15;
double* gea_dense_16;
std::size_t gea_dense_extent_16;
double* gea_dense_17;
double* gea_dense_18;
std::size_t gea_dense_extent_18;
double* gea_dense_19;
bool gea_dense_ok_1;
double b4;
b5 = (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b6 = (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b7 = (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b8 = (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b9 = (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b2 = (0);
v18 = b12;
v19 = b13;
v20 = b12;
v21 = b12;
v22 = b10;
gea_dense_extent_10 = gea_arg_0->size();
gea_dense_10 = gea_dense_extent_10 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_11 = b5->data();
gea_dense_extent_12 = gea_arg_1->size();
gea_dense_12 = gea_dense_extent_12 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_13 = b6->data();
gea_dense_extent_14 = gea_arg_2->size();
gea_dense_14 = gea_dense_extent_14 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_15 = b7->data();
gea_dense_extent_16 = gea_arg_3->size();
gea_dense_16 = gea_dense_extent_16 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_17 = b8->data();
gea_dense_extent_18 = gea_arg_4->size();
gea_dense_18 = gea_dense_extent_18 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_19 = b9->data();
gea_dense_ok_1 = gea::denseIndexWindow(b5->size(), b2, 0, v18, 1, false, false) && gea::denseIndexWindow(b6->size(), b2, 0, v18, 1, false, false) && gea::denseIndexWindow(b7->size(), b2, 0, v18, 1, false, false) && gea::denseIndexWindow(b8->size(), b2, 0, v18, 1, false, false) && gea::denseIndexWindow(b9->size(), b2, 0, v18, 1, false, false);
block7:
if (!((b2) < v18)) goto block11;
b4 = (v22 + (gea::remainder((((b2) - v19) + v20), v21)));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_11, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_1 && gea::denseCheckedIndex((b4), gea_dense_extent_10)) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_10, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_0->elementAt((b4)))))); else b5->setElementIntegerAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_1 && gea::denseCheckedIndex((b4), gea_dense_extent_10)) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_10, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_0->elementAt((b4))))));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_13, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_12) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_12, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_1->elementIntegerAtIndex((b4)))))); else b6->setElementIntegerAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_12) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_12, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_1->elementIntegerAtIndex((b4))))));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_15, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_14) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_14, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b4)))))); else b7->setElementIntegerAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_14) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_14, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b4))))));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<double>::writeInBounds(gea_dense_17, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_16) ? gea_dense_16[static_cast<std::size_t>((b4))] : gea_arg_3->elementAtIndex((b4))))); else b8->setElementAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_16) ? gea_dense_16[static_cast<std::size_t>((b4))] : gea_arg_3->elementAtIndex((b4)))));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<double>::writeInBounds(gea_dense_19, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_18) ? gea_dense_18[static_cast<std::size_t>((b4))] : gea_arg_4->elementAtIndex((b4))))); else b9->setElementAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_18) ? gea_dense_18[static_cast<std::size_t>((b4))] : gea_arg_4->elementAtIndex((b4)))));
b2 = ((b2) + 1);
goto block7;
block11:
{
long long b0;
long long v47;
long long v48;
uint8_t* gea_dense_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
uint8_t* gea_dense_2;
uint8_t* gea_dense_3;
std::size_t gea_dense_extent_3;
uint8_t* gea_dense_4;
uint8_t* gea_dense_5;
std::size_t gea_dense_extent_5;
double* gea_dense_6;
double* gea_dense_7;
std::size_t gea_dense_extent_7;
double* gea_dense_8;
double* gea_dense_9;
std::size_t gea_dense_extent_9;
bool gea_dense_ok_0;
long long b1;
b0 = (0);
v47 = b12;
v48 = b10;
gea_dense_0 = b5->data();
gea_dense_extent_1 = gea_arg_0->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_2 = b6->data();
gea_dense_extent_3 = gea_arg_1->size();
gea_dense_3 = gea_dense_extent_3 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_4 = b7->data();
gea_dense_extent_5 = gea_arg_2->size();
gea_dense_5 = gea_dense_extent_5 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_6 = b8->data();
gea_dense_extent_7 = gea_arg_3->size();
gea_dense_7 = gea_dense_extent_7 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_8 = b9->data();
gea_dense_extent_9 = gea_arg_4->size();
gea_dense_9 = gea_dense_extent_9 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_0 = gea::denseIndexWindow(b5->size(), b0, 0, v47, 1, false, false) && gea::denseIndexWindow(b6->size(), b0, 0, v47, 1, false, false) && gea::denseIndexWindow(b7->size(), b0, 0, v47, 1, false, false) && gea::denseIndexWindow(b8->size(), b0, 0, v47, 1, false, false) && gea::denseIndexWindow(b9->size(), b0, 0, v47, 1, false, false);
block12:
if (!((b0) < v47)) goto block16;
b1 = (v48 + (b0));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b0))) : static_cast<long long>(b5->elementIntegerAtIndex((b0)))))); else gea_arg_0->setElementIntegerAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b0))) : static_cast<long long>(b5->elementIntegerAtIndex((b0))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_3)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_3, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b0))) : static_cast<long long>(b6->elementIntegerAtIndex((b0)))))); else gea_arg_1->setElementIntegerAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b0))) : static_cast<long long>(b6->elementIntegerAtIndex((b0))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_5)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_5, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_4, static_cast<std::size_t>((b0))) : static_cast<long long>(b7->elementIntegerAtIndex((b0)))))); else gea_arg_2->setElementIntegerAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_4, static_cast<std::size_t>((b0))) : static_cast<long long>(b7->elementIntegerAtIndex((b0))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_7)) gea::TypedArray<double>::writeInBounds(gea_dense_7, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_6[static_cast<std::size_t>((b0))] : b8->elementAtIndex((b0))))); else gea_arg_3->setElementAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_6[static_cast<std::size_t>((b0))] : b8->elementAtIndex((b0)))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_9)) gea::TypedArray<double>::writeInBounds(gea_dense_9, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_8[static_cast<std::size_t>((b0))] : b9->elementAtIndex((b0))))); else gea_arg_4->setElementAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_8[static_cast<std::size_t>((b0))] : b9->elementAtIndex((b0)))));
b0 = ((b0) + 1);
goto block12;
block16:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b10), (b12));
return;
}
}
}
}
void gea_body_fn_decl_f4_775(gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, long long gea_arg_5, double gea_arg_6) {
long long b10;
long long b11;
b10 = gea_arg_5;
b11 = (gea_body_fn_decl_f4_187((gea_arg_6)));
if (!(((b11)) <= 1LL)) goto block3;
return;
block3:
{
gea::Ref<gea::TypedArray<uint8_t>> b5;
gea::Ref<gea::TypedArray<uint8_t>> b6;
gea::Ref<gea::TypedArray<uint8_t>> b7;
gea::Ref<gea::TypedArray<double>> b8;
gea::Ref<gea::TypedArray<double>> b9;
long long b2;
long long v9;
long long v10;
long long v11;
long long v12;
uint8_t* gea_dense_10;
std::size_t gea_dense_extent_10;
uint8_t* gea_dense_11;
uint8_t* gea_dense_12;
uint8_t* gea_dense_13;
std::size_t gea_dense_extent_13;
uint8_t* gea_dense_14;
double* gea_dense_15;
std::size_t gea_dense_extent_15;
double* gea_dense_16;
double* gea_dense_17;
std::size_t gea_dense_extent_17;
double* gea_dense_18;
bool gea_dense_ok_1;
long long b3;
long long b4;
b5 = (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b6 = (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b7 = (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b8 = (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b9 = (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((32)))));
b2 = (0);
v9 = b11;
v10 = b11;
v11 = v10 - (1);
v12 = b10;
gea_dense_extent_10 = gea_arg_0->size();
gea_dense_10 = gea_dense_extent_10 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_11 = b5->data();
gea_dense_12 = b6->data();
gea_dense_extent_13 = gea_arg_2->size();
gea_dense_13 = gea_dense_extent_13 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_14 = b7->data();
gea_dense_extent_15 = gea_arg_3->size();
gea_dense_15 = gea_dense_extent_15 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_16 = b8->data();
gea_dense_extent_17 = gea_arg_4->size();
gea_dense_17 = gea_dense_extent_17 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_18 = b9->data();
gea_dense_ok_1 = gea::denseIndexWindow(b5->size(), b2, 0, v9, 1, false, false) && gea::denseIndexWindow(b6->size(), b2, 0, v9, 1, false, false) && gea::denseIndexWindow(b7->size(), b2, 0, v9, 1, false, false) && gea::denseIndexWindow(b8->size(), b2, 0, v9, 1, false, false) && gea::denseIndexWindow(b9->size(), b2, 0, v9, 1, false, false);
block4:
if (!((b2) < v9)) goto block8;
b3 = (v11 - (b2));
b4 = (v12 + (b3));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_11, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_10) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_10, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b4)))))); else b5->setElementIntegerAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_10) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_10, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b4))))));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_12, static_cast<std::size_t>((b2)), (0)); else b6->setElementIntegerAtIndex((b2), (0));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_14, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_13) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_13, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b4)))))); else b7->setElementIntegerAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_13) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_13, static_cast<std::size_t>((b4))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b4))))));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<double>::writeInBounds(gea_dense_16, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_15) ? gea_dense_15[static_cast<std::size_t>((b4))] : gea_arg_3->elementAtIndex((b4))))); else b8->setElementAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_15) ? gea_dense_15[static_cast<std::size_t>((b4))] : gea_arg_3->elementAtIndex((b4)))));
if (GEA_LIKELY(gea_dense_ok_1)) gea::TypedArray<double>::writeInBounds(gea_dense_18, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_17) ? gea_dense_17[static_cast<std::size_t>((b4))] : gea_arg_4->elementAtIndex((b4))))); else b9->setElementAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_1 && static_cast<std::size_t>((b4)) < gea_dense_extent_17) ? gea_dense_17[static_cast<std::size_t>((b4))] : gea_arg_4->elementAtIndex((b4)))));
b2 = ((b2) + 1);
goto block4;
block8:
{
long long b0;
long long v34;
long long v35;
uint8_t* gea_dense_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
uint8_t* gea_dense_2;
uint8_t* gea_dense_3;
std::size_t gea_dense_extent_3;
uint8_t* gea_dense_4;
uint8_t* gea_dense_5;
std::size_t gea_dense_extent_5;
double* gea_dense_6;
double* gea_dense_7;
std::size_t gea_dense_extent_7;
double* gea_dense_8;
double* gea_dense_9;
std::size_t gea_dense_extent_9;
bool gea_dense_ok_0;
long long b1;
b0 = (0);
v34 = b11;
v35 = b10;
gea_dense_0 = b5->data();
gea_dense_extent_1 = gea_arg_0->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_2 = b6->data();
gea_dense_extent_3 = gea_arg_1->size();
gea_dense_3 = gea_dense_extent_3 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_4 = b7->data();
gea_dense_extent_5 = gea_arg_2->size();
gea_dense_5 = gea_dense_extent_5 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_6 = b8->data();
gea_dense_extent_7 = gea_arg_3->size();
gea_dense_7 = gea_dense_extent_7 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_8 = b9->data();
gea_dense_extent_9 = gea_arg_4->size();
gea_dense_9 = gea_dense_extent_9 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_0 = gea::denseIndexWindow(b5->size(), b0, 0, v34, 1, false, false) && gea::denseIndexWindow(b6->size(), b0, 0, v34, 1, false, false) && gea::denseIndexWindow(b7->size(), b0, 0, v34, 1, false, false) && gea::denseIndexWindow(b8->size(), b0, 0, v34, 1, false, false) && gea::denseIndexWindow(b9->size(), b0, 0, v34, 1, false, false);
block9:
if (!((b0) < v34)) goto block13;
b1 = (v35 + (b0));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b0))) : static_cast<long long>(b5->elementIntegerAtIndex((b0)))))); else gea_arg_0->setElementIntegerAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b0))) : static_cast<long long>(b5->elementIntegerAtIndex((b0))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_3)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_3, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b0))) : static_cast<long long>(b6->elementIntegerAtIndex((b0)))))); else gea_arg_1->setElementIntegerAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b0))) : static_cast<long long>(b6->elementIntegerAtIndex((b0))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_5)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_5, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_4, static_cast<std::size_t>((b0))) : static_cast<long long>(b7->elementIntegerAtIndex((b0)))))); else gea_arg_2->setElementIntegerAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_4, static_cast<std::size_t>((b0))) : static_cast<long long>(b7->elementIntegerAtIndex((b0))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_7)) gea::TypedArray<double>::writeInBounds(gea_dense_7, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_6[static_cast<std::size_t>((b0))] : b8->elementAtIndex((b0))))); else gea_arg_3->setElementAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_6[static_cast<std::size_t>((b0))] : b8->elementAtIndex((b0)))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_9)) gea::TypedArray<double>::writeInBounds(gea_dense_9, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_8[static_cast<std::size_t>((b0))] : b9->elementAtIndex((b0))))); else gea_arg_4->setElementAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0) ? gea_dense_8[static_cast<std::size_t>((b0))] : b9->elementAtIndex((b0)))));
b0 = ((b0) + 1);
goto block9;
block13:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b10), (b11));
return;
}
}
}
void gea_body_fn_decl_f4_1003_stable_borrow(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7) {
long long v0;
long long b4;
long long b5;
long long b6;
b4 = gea_arg_5;
b5 = gea_arg_7;
b6 = (gea_body_fn_decl_f4_187((gea_arg_6)));
if (!(((b5)) < 1LL)) goto block2;
v0 = (1);
goto block3;
block2:
{
long long v1;
if (!((b5) > (b6))) goto block5;
v1 = (b6);
goto block6;
block5:
v1 = (gea::integerBitwiseOr((b5), (0)));
block6:
v0 = v1;
}
block3:
{
double v3;
long long b7;
double b1;
long long b0;
long long v15;
long long v16;
long long v17;
long long v18;
long long v19;
uint8_t* gea_dense_0;
std::size_t gea_dense_extent_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
uint8_t* gea_dense_2;
std::size_t gea_dense_extent_2;
double* gea_dense_3;
std::size_t gea_dense_extent_3;
double* gea_dense_4;
std::size_t gea_dense_extent_4;
bool gea_dense_ok_0;
long long b3;
long long b2;
long long v35;
b7 = v0;
b1 = (0);
b0 = (0);
v15 = b6;
v16 = b4;
v17 = b7;
v18 = b6;
v19 = -(1);
gea_dense_extent_0 = gea_arg_0->size();
gea_dense_0 = gea_dense_extent_0 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_extent_1 = gea_arg_1->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_extent_2 = gea_arg_2->size();
gea_dense_2 = gea_dense_extent_2 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_extent_3 = gea_arg_3->size();
gea_dense_3 = gea_dense_extent_3 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_extent_4 = gea_arg_4->size();
gea_dense_4 = gea_dense_extent_4 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_0 = true;
block7:
if (!((b0) < v15)) goto block11;
b3 = (v16 + (b0));
b1 = ((b1) + v17);
b2 = (0);
if (!((b1) >= v18)) goto block14;
b1 = ((b1) - (b6));
b2 = (1);
block14:
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b3)) < gea_dense_extent_0)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b3)), (b2)); else gea_arg_0->setElementIntegerAtIndex((b3), (b2));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b3)) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b3)), (0)); else gea_arg_1->setElementIntegerAtIndex((b3), (0));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b3)) < gea_dense_extent_2)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b3)), (1)); else gea_arg_2->setElementIntegerAtIndex((b3), (1));
v35 = b3;
if (!(((b2)) != 0LL)) goto block19;
{
bool v2;
v2 = (((b0)) == 0LL);
if (!(v2)) goto block19;
v3 = (1);
goto block20;
}
block19:
v3 = (0.85);
block20:
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>(v35) < gea_dense_extent_3)) gea::TypedArray<double>::writeInBounds(gea_dense_3, static_cast<std::size_t>(v35), v3); else gea_arg_3->setElementAtIndex(v35, v3);
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b3)) < gea_dense_extent_4)) gea::TypedArray<double>::writeIntegerInBounds(gea_dense_4, static_cast<std::size_t>((b3)), v19); else gea_arg_4->setElementIntegerAtIndex((b3), v19);
b0 = ((b0) + 1);
goto block7;
block11:
if (!(((gea_arg_0->elementIntegerAtIndex((b4)))) == 0LL)) goto block26;
{
bool v4;
v4 = (((gea_arg_0->elementIntegerAtIndex((((b4) + (b6)) - (1))))) != 0LL);
if (!(v4)) goto block26;
gea_body_fn_decl_f4_516(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, (b4), (b6), (1));
}
block26:
gea_body_fn_decl_f1_129(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, (b4), (b6));
return;
}
}
void gea_body_fn_decl_f4_1003(gea::Ref<gea::TypedArray<uint8_t>> gea_arg_0, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_1, gea::Ref<gea::TypedArray<uint8_t>> gea_arg_2, gea::Ref<gea::TypedArray<double>> gea_arg_3, gea::Ref<gea::TypedArray<double>> gea_arg_4, long long gea_arg_5, double gea_arg_6, long long gea_arg_7) {
return gea_body_fn_decl_f4_1003_stable_borrow(gea_arg_0, gea_arg_1, gea_arg_2, gea_arg_3, gea_arg_4, std::move(gea_arg_5), std::move(gea_arg_6), std::move(gea_arg_7));
}
long long gea_body_fn_decl_f4_1212(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, double gea_arg_6, double gea_arg_7) {
long long v0;
long long b6;
long long b7;
long long v15;
b6 = gea_arg_5;
b7 = (gea_body_fn_decl_f4_187((gea_arg_6)));
v15 = gea::unsignedRightShift((gea_arg_7), (0));
if (!(((v15) != 0))) goto block2;
v0 = v15;
goto block3;
block2:
v0 = (324508639);
block3:
{
long long v1;
long long v3;
long long v5;
double v7;
bool v8;
double v11;
long long b2;
long long b0;
long long v17;
long long v18;
uint8_t* gea_dense_0;
std::size_t gea_dense_extent_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
uint8_t* gea_dense_2;
std::size_t gea_dense_extent_2;
double* gea_dense_3;
std::size_t gea_dense_extent_3;
double* gea_dense_4;
std::size_t gea_dense_extent_4;
bool gea_dense_ok_0;
long long b5;
long long b1;
long long v61;
long long v66;
long long v71;
long long v79;
bool v81;
b2 = v0;
b0 = (0);
v17 = b7;
v18 = b6;
gea_dense_extent_0 = gea_arg_0->size();
gea_dense_0 = gea_dense_extent_0 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_extent_1 = gea_arg_1->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_extent_2 = gea_arg_2->size();
gea_dense_2 = gea_dense_extent_2 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_extent_3 = gea_arg_3->size();
gea_dense_3 = gea_dense_extent_3 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_extent_4 = gea_arg_4->size();
gea_dense_4 = gea_dense_extent_4 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_0 = true;
block4:
if (!((b0) < v17)) goto block8;
{
double b3;
double b4;
b2 = (gea::integerBitwiseXor((b2), (gea::integerLeftShift((b2), (13)))));
b2 = (gea::integerBitwiseXor((b2), (gea::integerUnsignedRightShift((b2), (17)))));
b2 = (gea::integerBitwiseXor((b2), (gea::integerLeftShift((b2), (5)))));
b2 = (gea::integerUnsignedRightShift((b2), (0)));
b3 = (static_cast<double>((gea::integerBitwiseAnd((b2), (65535)))) / static_cast<double>((65535)));
b2 = (gea::integerBitwiseXor((b2), (gea::integerLeftShift((b2), (13)))));
b2 = (gea::integerBitwiseXor((b2), (gea::integerUnsignedRightShift((b2), (17)))));
b2 = (gea::integerBitwiseXor((b2), (gea::integerLeftShift((b2), (5)))));
b2 = (gea::integerUnsignedRightShift((b2), (0)));
b4 = (static_cast<double>((gea::integerBitwiseAnd((b2), (65535)))) / static_cast<double>((65535)));
b5 = (v18 + (b0));
if (!((b3) < (0.62))) goto block10;
v1 = (1);
goto block11;
block10:
v1 = (0);
block11:
b1 = v1;
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b5)) < gea_dense_extent_0)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b5)), (b1)); else gea_arg_0->setElementIntegerAtIndex((b5), (b1));
v61 = b5;
if (!(((b1)) != 0LL)) goto block16;
{
bool v2;
v2 = ((b4) < (0.16));
if (!(v2)) goto block16;
v3 = (1);
goto block17;
}
block16:
v3 = (0);
block17:
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>(v61) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>(v61), v3); else gea_arg_1->setElementIntegerAtIndex(v61, v3);
v66 = b5;
if (!(((b1)) != 0LL)) goto block22;
{
bool v4;
v4 = ((b4) > (0.9));
if (!(v4)) goto block22;
v5 = (2);
goto block23;
}
block22:
v5 = (1);
block23:
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>(v66) < gea_dense_extent_2)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_2, static_cast<std::size_t>(v66), v5); else gea_arg_2->setElementIntegerAtIndex(v66, v5);
v71 = b5;
if (!(((b1)) != 0LL)) goto block25;
{
double v6;
if (!((b4) > (0.72))) goto block27;
v6 = (1);
goto block28;
block27:
v6 = ((0.65) + (gea::float64Product((b3) * (0.25))));
block28:
v7 = v6;
goto block29;
}
block25:
v7 = (0.85);
block29:
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>(v71) < gea_dense_extent_3)) gea::TypedArray<double>::writeInBounds(gea_dense_3, static_cast<std::size_t>(v71), v7); else gea_arg_3->setElementAtIndex(v71, v7);
v79 = b5;
v81 = ((b1)) != 0LL;
if (!(v81)) goto block31;
v8 = ((((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b5)) < gea_dense_extent_1) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b5))) : static_cast<long long>(gea_arg_1->elementIntegerAtIndex((b5)))))) == 0LL);
goto block32;
block31:
v8 = v81;
block32:
{
bool v9;
if (!(v8)) goto block34;
v9 = ((b4) > (0.2));
goto block35;
block34:
v9 = v8;
block35:
if (!(v9)) goto block40;
{
bool v10;
v10 = ((b4) < (0.34));
if (!(v10)) goto block40;
v11 = (0.25);
goto block41;
}
block40:
v11 = (-(1));
block41:
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>(v79) < gea_dense_extent_4)) gea::TypedArray<double>::writeInBounds(gea_dense_4, static_cast<std::size_t>(v79), v11); else gea_arg_4->setElementAtIndex(v79, v11);
b0 = ((b0) + 1);
goto block4;
}
}
block8:
gea_body_fn_decl_f1_129(std::move(gea_arg_0), std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), (b6), (b7));
return (b2);
}
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f18_649(const gea::Ref<gea_class_decl_f18_646>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((8)))));
}
long long gea_body_fn_decl_f18_657_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& , double gea_arg_0, double gea_arg_1, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_2) {
double v2;
v2 = gea_arg_2->openOverlay;
if (!(v2 == (1))) goto block3;
{
bool v6;
v6 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (286), (54), (336), (256));
if (!(!v6)) goto block6;
return (0);
block6:
{
long long b6;
long long v8;
long long v9;
long long v10;
long long v11;
double v12;
double v13;
b6 = (0);
v8 = static_cast<long long>((286)) + (8);
v9 = static_cast<long long>((160)) + (4);
v10 = static_cast<long long>((54)) + (8);
v11 = static_cast<long long>((28)) + (2);
v12 = gea_arg_0;
v13 = gea_arg_1;
block7:
if (!(((b6)) < 16LL)) goto block11;
{
long long v0;
if (!(((b6)) < 8LL)) goto block13;
v0 = (0);
goto block14;
block13:
v0 = (1);
block14:
{
long long b7;
long long b8;
long long b9;
long long b10;
bool v28;
b7 = v0;
b8 = (gea::integerRemainder((b6), (8)));
b9 = (v8 + ((b7) * v9));
b10 = (v10 + ((b8) * v11));
v28 = gea_body_fn_decl_f7_70(v12, v13, (b9), (b10), (160), (28));
if (v28) goto block15;
b6 = ((b6) + 1);
goto block7;
block15:
return ((500) + (b6));
}
}
block11:
return (580);
}
}
block3:
if (!(v2 == (3))) goto block20;
{
bool v36;
v36 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (720), (412), (332), (152));
if (!(!v36)) goto block23;
return (0);
block23:
{
long long b11;
long long b12;
long long b13;
long long b1;
long long v38;
long long v39;
long long v40;
long long v41;
long long v42;
long long v43;
long long v44;
long long v45;
double v46;
double v47;
long long v48;
long long v49;
b11 = (3);
b12 = (100);
b13 = (26);
b1 = (0);
v38 = b11;
v39 = b11;
v40 = static_cast<long long>((720)) + (10);
v41 = b12;
v42 = v41 + (6);
v43 = static_cast<long long>((412)) + (26);
v44 = b13;
v45 = v44 + (5);
v46 = gea_arg_0;
v47 = gea_arg_1;
v48 = b12;
v49 = b13;
block24:
if (!(((b1)) < 12LL)) goto block28;
{
long long b2;
double b3;
long long b4;
double b5;
bool v65;
b2 = (gea::integerRemainder((b1), v38));
b3 = (gea::host::Math::detail::floor_invoke(nullptr, static_cast<double>((static_cast<double>((b1)) / static_cast<double>(v39)))));
b4 = (v40 + ((b2) * v42));
b5 = (v43 + (gea::float64Product((b3) * v45)));
v65 = gea_body_fn_decl_f7_70(v46, v47, (b4), (b5), v48, v49);
if (v65) goto block29;
b1 = ((b1) + 1);
goto block24;
block29:
return ((530) + (b1));
}
block28:
return (580);
}
}
block20:
if (!(v2 == (2))) goto block37;
{
bool v1;
double v71;
v71 = gea_arg_2->popoverStepIndex;
v1 = (v71 >= (0));
if (!(v1)) goto block37;
{
long long v73;
double b14;
double b15;
double b16;
long long b17;
bool v85;
if (!(static_cast<bool>(gea_arg_2))) gea::host::throwGetPropertyOfNullish<void>();
v73 = gea_body_fn_decl_f3_3921(gea_arg_2);
b14 = (v71 - v73);
b15 = (gea_body_fn_decl_f7_40((b14), (0), (static_cast<long long>((16)) - (1))));
b16 = (gea_body_fn_decl_f19_1847((b15)));
b17 = (gea_body_fn_decl_f19_1926());
v85 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (b16), (b17), (252), (188));
if (!(!v85)) goto block40;
return (0);
block40:
{
bool v94;
v94 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (((b16) + (252)) - (26)), ((b17) + (6)), (20), (20));
if (!(v94)) goto block43;
return (560);
block43:
{
bool v101;
v101 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), ((b16) + (10)), ((b17) + (34)), (72), (24));
if (!(v101)) goto block46;
return (561);
block46:
{
bool v108;
v108 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), ((b16) + (88)), ((b17) + (34)), (76), (24));
if (!(v108)) goto block49;
return (562);
block49:
{
bool v115;
v115 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), ((b16) + (170)), ((b17) + (34)), (72), (24));
if (!(v115)) goto block52;
return (563);
block52:
{
bool v123;
v123 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), ((b16) + (10)), ((b17) + (74)), (static_cast<long long>((252)) - (20)), (24));
if (!(v123)) goto block55;
return (564);
block55:
{
bool v131;
v131 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (((b16) + (252)) - (56)), ((b17) + (112)), (46), (22));
if (!(v131)) goto block58;
return (566);
block58:
{
bool v139;
v139 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), ((b16) + (10)), ((b17) + (112)), (static_cast<long long>((252)) - (72)), (22));
if (!(v139)) goto block61;
return (565);
block61:
{
double b18;
long long b19;
long long b0;
double v142;
double v143;
double v144;
long long v145;
long long v146;
long long v147;
long long v148;
b18 = ((b16) + (74));
b19 = (42);
b0 = (0);
v142 = gea_arg_0;
v143 = gea_arg_1;
v144 = b18;
v145 = b19;
v146 = b17;
v147 = v146 + (152);
v148 = b19;
block62:
if (!(((b0)) < 4LL)) goto block66;
{
bool v154;
v154 = gea_body_fn_decl_f7_70(v142, v143, (v144 + ((b0) * v145)), v147, v148, (24));
if (v154) goto block67;
b0 = ((b0) + 1);
goto block62;
block67:
return ((570) + (b0));
}
block66:
return (580);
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
block37:
if (!(v2 == (4))) goto block72;
{
bool v162;
v162 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (320), (166), (440), (276));
if (!(!v162)) goto block75;
return (0);
block75:
{
bool v170;
v170 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), ((static_cast<long long>((320)) + (440)) - (86)), ((static_cast<long long>((166)) + (276)) - (38)), (72), (26));
if (!(v170)) goto block78;
return (590);
block78:
{
bool v176;
v176 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), ((static_cast<long long>((320)) + (440)) - (30)), (static_cast<long long>((166)) + (10)), (22), (22));
if (!(v176)) goto block81;
return (590);
block81:
return (580);
}
}
}
block72:
return (0);
}
long long gea_body_fn_decl_f18_657(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f3_1320> gea_arg_2) {
return gea_body_fn_decl_f18_657_stable_borrow(gea_this, std::move(gea_arg_0), std::move(gea_arg_1), gea_arg_2);
}
long long gea_body_fn_decl_f18_1223_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, double gea_arg_1, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_2) {

if (!((gea_arg_2->openOverlay) != (0))) goto block3;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f18_657_stable_borrow(gea_this, (gea_arg_0), (gea_arg_1), gea_arg_2));
block3:
{
bool v13;
v13 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (286), (16), (28), (32));
if (!(v13)) goto block6;
return (1);
block6:
{
bool v16;
v16 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (318), (16), (236), (32));
if (!(v16)) goto block9;
return (3);
block9:
{
bool v19;
v19 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (558), (16), (28), (32));
if (!(v19)) goto block12;
return (2);
block12:
{
bool v22;
v22 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (590), (16), (42), (32));
if (!(v22)) goto block15;
return (4);
block15:
{
bool v25;
v25 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (648), (16), (72), (32));
if (!(v25)) goto block18;
return (5);
block18:
{
bool v28;
v28 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (720), (16), (72), (32));
if (!(v28)) goto block21;
return (6);
block21:
{
bool v31;
v31 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (808), (16), (44), (32));
if (!(v31)) goto block24;
return (7);
block24:
{
bool v34;
v34 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (856), (16), (44), (32));
if (!(v34)) goto block27;
return (8);
block27:
{
bool v37;
v37 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (910), (16), (96), (32));
if (!(v37)) goto block30;
return (9);
block30:
{
bool v40;
v40 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (1014), (16), (50), (32));
if (!(v40)) goto block33;
return (10);
block33:
{
bool v43;
v43 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (28), (104), (136), (44));
if (!(v43)) goto block36;
return (12);
block36:
{
bool v46;
v46 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (172), (104), (86), (20));
if (!(v46)) goto block39;
return (11);
block39:
{
bool v49;
v49 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (172), (128), (86), (20));
if (!(v49)) goto block42;
return (13);
block42:
{
bool v52;
v52 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (28), (162), (28), (42));
if (!(v52)) goto block45;
return (14);
block45:
{
bool v55;
v55 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (60), (162), (166), (42));
if (!(v55)) goto block48;
return (15);
block48:
{
bool v58;
v58 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (230), (162), (28), (42));
if (!(v58)) goto block51;
return (16);
block51:
{
long long b3;
double v59;
double v60;
b3 = (0);
v59 = gea_arg_0;
v60 = gea_arg_1;
block52:
if (!(((b3)) < 7LL)) goto block56;
{
long long v64;
long long v66;
bool v69;
v64 = gea_body_fn_decl_f19_1656((b3));
v66 = gea_body_fn_decl_f19_1708((b3));
v69 = gea_body_fn_decl_f7_122(v59, v60, v64, v66, (gea_body_fn_decl_f19_1760((b3))));
if (v69) goto block57;
b3 = ((b3) + 1);
goto block52;
block57:
return ((100) + (b3));
}
block56:
{
long long b2;
double v74;
double v75;
b2 = (0);
v74 = gea_arg_0;
v75 = gea_arg_1;
block60:
if (!(((b2)) < 4LL)) goto block64;
{
bool v81;
v81 = gea_body_fn_decl_f7_70(v74, v75, ((560) + ((b2) * (60))), (222), (60), (24));
if (v81) goto block65;
b2 = ((b2) + 1);
goto block60;
block65:
return ((40) + (b2));
}
block64:
{
bool v88;
v88 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (934), (120), (30), (26));
if (!(v88)) goto block70;
return (17);
block70:
{
bool v91;
v91 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (1022), (120), (30), (26));
if (!(v91)) goto block73;
return (18);
block73:
if (!((gea_arg_2->stereoMode) == (1))) goto block76;
{
bool v96;
v96 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (934), (174), (30), (26));
if (!(v96)) goto block79;
return (19);
block79:
{
bool v99;
v99 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (1022), (174), (30), (26));
if (!(v99)) goto block76;
return (20);
}
}
block76:
{
long long b1;
double v100;
double v101;
b1 = (0);
v100 = gea_arg_0;
v101 = gea_arg_1;
block83:
if (!(((b1)) < 4LL)) goto block87;
{
bool v107;
v107 = gea_body_fn_decl_f7_70(v100, v101, ((834) + (gea::float64Product((b1) * (54.5)))), (222), (54.5), (24));
if (v107) goto block88;
b1 = ((b1) + 1);
goto block83;
block88:
return ((50) + (b1));
}
block87:
{
bool v114;
v114 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (296), (382), (58), (24));
if (!(v114)) goto block93;
return (21);
block93:
{
bool v117;
v117 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (354), (382), (58), (24));
if (!(v117)) goto block96;
return (22);
block96:
if (!((gea_arg_2->stereoMode) == (3))) goto block99;
{
bool v122;
v122 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (424), (382), (34), (24));
if (!(v122)) goto block102;
return (23);
block102:
{
bool v125;
v125 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (458), (382), (34), (24));
if (!(v125)) goto block99;
return (24);
}
}
block99:
{
bool v128;
v128 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (954), (382), (98), (24));
if (!(v128)) goto block108;
return (25);
block108:
{
long long b16;
double b17;
long long b7;
long long v131;
double v132;
if (!(static_cast<bool>(gea_arg_2))) gea::host::throwGetPropertyOfNullish<void>();
b16 = (gea_body_fn_decl_f3_3921(gea_arg_2));
if (!(static_cast<bool>(gea_arg_2))) gea::host::throwGetPropertyOfNullish<void>();
b17 = (gea_body_fn_decl_f3_3831(gea_arg_2));
b7 = (0);
v131 = b16;
v132 = b17;
block109:
if (!(((b7)) < 16LL)) goto block113;
{
long long b15;
b15 = (v131 + (b7));
if (!((b15) >= gea::integerBoundGreaterEqual(v132))) goto block116;
block110:
b7 = ((b7) + 1);
goto block109;
block116:
{
bool v0;
double b14;
bool v145;
b14 = (gea_body_fn_decl_f19_1778((b7)));
v145 = (b7) < (static_cast<long long>((16)) - (1));
if (!(v145)) goto block118;
v0 = (((b15) + (1)) < gea::integerBoundLess((b17)));
goto block119;
block118:
v0 = v145;
block119:
{
bool v1;
bool b13;
bool v152;
b13 = v0;
v152 = (b7) == (static_cast<long long>((16)) - (1));
if (!(v152)) goto block121;
v1 = (((b16)) == 0LL);
goto block122;
block121:
v1 = v152;
block122:
{
bool v2;
if (!(v1)) goto block124;
v2 = ((b17) > (16));
goto block125;
block124:
v2 = v1;
block125:
{
bool v3;
bool b11;
bool b12;
bool v161;
b11 = v2;
b12 = ((b15) == ((b17) - (1)));
v161 = b13;
if (!(v161)) goto block127;
v3 = v161;
goto block128;
block127:
v3 = (b11);
block128:
if (v3) goto block132;
{
bool v4;
v4 = (b12);
if (!(v4)) goto block110;
}
block132:
{
long long v5;
if (!(b13)) goto block136;
{
long long v166;
v166 = gea_body_fn_decl_f19_1816((b7));
v5 = v166;
goto block137;
}
block136:
v5 = (10);
block137:
{
long long b8;
double b9;
long long b10;
bool v177;
b8 = v5;
b9 = (((b14) + (54)) - (2));
b10 = ((b8) + (4));
v177 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (b9), (static_cast<long long>((414)) + (26)), (b10), (86));
if (!(v177)) goto block110;
return ((300) + (b7));
}
}
}
}
}
}
}
block113:
{
long long b4;
long long v180;
double v181;
b4 = (0);
v180 = b16;
v181 = b17;
block141:
if (!(((b4)) < 16LL)) goto block145;
{
long long b6;
b6 = (v180 + (b4));
if (!((b6) >= gea::integerBoundGreaterEqual(v181))) goto block148;
block142:
b4 = ((b4) + 1);
goto block141;
block148:
{
double b5;
bool v198;
b5 = (gea_body_fn_decl_f19_1778((b4)));
v198 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), ((b5) + (3)), (static_cast<long long>((414)) + (120)), (static_cast<long long>((54)) - (6)), (20));
if (!(v198)) goto block151;
return ((400) + (b4));
block151:
{
bool v204;
v204 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (b5), (414), (54), (144));
if (!(v204)) goto block142;
return ((200) + (b4));
}
}
}
block145:
{
long long b0;
double v207;
double v208;
b0 = (0);
v207 = gea_arg_0;
v208 = gea_arg_1;
block155:
if (!(((b0)) < 6LL)) goto block159;
{
bool v214;
v214 = gea_body_fn_decl_f7_70(v207, v208, ((478) + ((b0) * (34))), (587), (34), (22));
if (v214) goto block160;
b0 = ((b0) + 1);
goto block155;
block160:
return ((60) + (b0));
}
block159:
{
bool v221;
v221 = gea_body_fn_decl_f7_70((gea_arg_0), (gea_arg_1), (692), (587), (76), (22));
if (!(v221)) goto block165;
return (26);
block165:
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
long long gea_body_fn_decl_f18_1223(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, double gea_arg_1, gea::Ref<gea_class_decl_f3_1320> gea_arg_2) {
return gea_body_fn_decl_f18_1223_stable_borrow(gea_this, std::move(gea_arg_0), std::move(gea_arg_1), gea_arg_2);
}
void gea_body_fn_decl_f18_1922_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1) {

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
b2 = (gea_body_fn_decl_f3_4248(gea_arg_0, v12, v13, (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f3_4287(gea_arg_0, v14, v15, (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f3_4326(gea_arg_0, v16, v17, (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b5 = (gea_body_fn_decl_f3_4365(gea_arg_0, v18, v19, (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b6 = (gea_body_fn_decl_f3_4404(gea_arg_0, v20, v21, (b1)));
if (!(!v22)) goto block17;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3957(gea_arg_0, (b7), (1), (b1), (b2), (b3), (b4), (b5), (b6));
block17:
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_317(gea_arg_0->events, v23, v24, (b1), (b2), (b3), (b4), (b5), (b6));
b0 = ((b0) + 1);
goto block10;
}
block14:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
return;
}
}
}
}
void gea_body_fn_decl_f18_1922(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f18_2104_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& , const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2) {
double v0;
bool b6;
b6 = ((gea_arg_0->stereoMode) == (3));
if (!(b6)) goto block2;
v0 = (gea_arg_2);
goto block3;
block2:
v0 = (2);
block3:
{
double b7;
long long b0;
double v6;
double v7;
double v8;
double v9;
double v10;
double v11;
double v12;
double v13;
double v14;
double v15;
bool v16;
double v17;
double v18;
b7 = v0;
b0 = (0);
v6 = gea_arg_1;
v7 = gea_arg_2;
v8 = gea_arg_1;
v9 = gea_arg_2;
v10 = gea_arg_1;
v11 = gea_arg_2;
v12 = gea_arg_1;
v13 = gea_arg_2;
v14 = gea_arg_1;
v15 = gea_arg_2;
v16 = b6;
v17 = gea_arg_1;
v18 = b7;
block4:
if (!(((b0)) < 32LL)) goto block8;
{
long long b1;
long long b2;
long long b3;
double b4;
double b5;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f3_4248(gea_arg_0, v6, v7, (b0)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_4287(gea_arg_0, v8, v9, (b0)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f3_4326(gea_arg_0, v10, v11, (b0)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f3_4365(gea_arg_0, v12, v13, (b0)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b5 = (gea_body_fn_decl_f3_4404(gea_arg_0, v14, v15, (b0)));
if (!(!v16)) goto block14;
{
bool v1;
v1 = ((gea_arg_2) == (0));
if (!(v1)) goto block14;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3957(gea_arg_0, (gea_arg_1), (1), (b0), (b1), (b2), (b3), (b4), (b5));
}
block14:
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_317(gea_arg_0->events, v17, v18, (b0), (b1), (b2), (b3), (b4), (b5));
b0 = ((b0) + 1);
goto block4;
}
block8:
return;
}
}
void gea_body_fn_decl_f18_2104(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2) {
return gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
void gea_body_fn_decl_f18_2244_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, bool gea_arg_2) {

if ((gea_arg_1) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_1) >= (gea_arg_0->activeLength));
if (v0) goto block4;
if (!(gea_arg_2)) goto block9;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
block9:
{
long long v1;
double b0;
double b1;
long long b2;
long long v17;
b0 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f3_3938(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_1905(gea_arg_0, (b0), (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v17 = gea_body_fn_decl_f3_4287(gea_arg_0, (b0), (b1), (gea_arg_1));
if (!((v17) != 0LL)) goto block11;
v1 = (0);
goto block12;
block11:
v1 = (1);
block12:
{
long long b3;
double b4;
b3 = v1;
b4 = (gea_body_fn_decl_f1_798((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b2), (gea_arg_0->activeLength), (gea_arg_1), (b3), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, (b4));
if (!(gea_arg_2)) goto block18;
{
bool v2;
v2 = ((b4) > (0));
if (!(v2)) goto block18;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
}
block18:
return;
}
}
}
block4:
return;
}
void gea_body_fn_decl_f18_2244(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, bool gea_arg_2) {
return gea_body_fn_decl_f18_2244_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
void gea_body_fn_decl_f18_2374_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, bool gea_arg_2) {

if ((gea_arg_1) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_1) >= (gea_arg_0->activeLength));
if (v0) goto block4;
if (!(gea_arg_2)) goto block9;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
block9:
{
bool v1;
double b0;
double b1;
long long b2;
long long b3;
double b4;
bool v25;
b0 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f3_3938(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_1905(gea_arg_0, (b0), (b1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f3_4248(gea_arg_0, (b0), (b1), (gea_arg_1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f3_4404(gea_arg_0, (b0), (b1), (gea_arg_1)));
v25 = ((b3)) != 0LL;
if (!(v25)) goto block11;
v1 = ((b4) >= (0));
goto block12;
block11:
v1 = v25;
block12:
{
bool v2;
if (!(v1)) goto block14;
v2 = ((b4) <= (0.4));
goto block15;
block14:
v2 = v1;
block15:
{
long long v3;
bool b5;
b5 = v2;
if (!(b5)) goto block17;
v3 = (0);
goto block18;
block17:
v3 = (1);
block18:
{
long long b6;
double b7;
b6 = v3;
b7 = (gea_body_fn_decl_f1_1042((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b2), (gea_arg_0->activeLength), (gea_arg_1), (b6), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, (b7));
if (!(gea_arg_2)) goto block24;
{
bool v4;
v4 = ((b7) > (0));
if (!(v4)) goto block24;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
}
block24:
return;
}
}
}
}
}
block4:
return;
}
void gea_body_fn_decl_f18_2374(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, bool gea_arg_2) {
return gea_body_fn_decl_f18_2374_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
void gea_body_fn_decl_f18_2537_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, long long gea_arg_1) {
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
long long v12;
long long b3;
long long b4;
bool v18;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
b1 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_3938(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v12 = gea_body_fn_decl_f3_1905(gea_arg_0, (b1), (b2));
b3 = (v12 + (b0));
b4 = (gea_arg_0->stepEnabled->elementIntegerAtIndex((b3)));
v18 = ((b4)) != 0LL;
if (!(v18)) goto block8;
v1 = ((gea_arg_0->stepLevel->elementAtIndex((b3))) >= (0.94));
goto block9;
block8:
v1 = v18;
block9:
{
double v2;
bool b5;
long long v23;
b5 = v1;
gea_arg_0->stepEnabled->setElementIntegerAtIndex((b3), (1));
v23 = b3;
if (!(b5)) goto block11;
v2 = (0.85);
goto block12;
block11:
v2 = (1);
block12:
{
gea::Ref<gea::TypedArray<uint8_t>> v25;
gea::Ref<gea::TypedArray<uint8_t>> v26;
gea::Ref<gea::TypedArray<uint8_t>> v27;
gea::Ref<gea::TypedArray<double>> v28;
gea::Ref<gea::TypedArray<double>> v29;
long long v32;
gea_arg_0->stepLevel->setElementAtIndex(v23, v2);
v25 = gea_arg_0->stepEnabled;
v26 = gea_arg_0->stepTie;
v27 = gea_arg_0->stepRatchet;
v28 = gea_arg_0->stepLevel;
v29 = gea_arg_0->stepGateOverride;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v32 = gea_body_fn_decl_f3_1905(gea_arg_0, (b1), (b2));
gea_body_fn_decl_f1_129(std::move(v25), std::move(v26), std::move(v27), std::move(v28), std::move(v29), v32, (gea_arg_0->activeLength));
gea_this->modScratch->setElementAtIndex(0, (b0));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, (1));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
return;
}
}
}
}
block4:
return;
}
void gea_body_fn_decl_f18_2537(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, long long gea_arg_1) {
return gea_body_fn_decl_f18_2537_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f18_2694_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, long long gea_arg_2, bool gea_arg_3) {
long long b0;
b0 = gea_arg_2;
if ((gea_arg_1) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_1) >= (gea_arg_0->activeLength));
if (v0) goto block4;
if (!(gea_arg_3)) goto block9;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
block9:
{
double b1;
double b2;
long long b3;
b1 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_3938(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f3_1905(gea_arg_0, (b1), (b2)));
if (!(((b0)) > 1LL)) goto block15;
{
bool v1;
v1 = (((gea_arg_0->stepEnabled->elementAt(((b3) + (gea_arg_1))))) == 0LL);
if (!(v1)) goto block15;
gea_arg_0->stepEnabled->setElement(((b3) + (gea_arg_1)), (1));
}
block15:
{
double b4;
b4 = (gea_body_fn_decl_f1_1179((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b3), (gea_arg_0->activeLength), (gea_arg_1), (b0), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, (b4));
if (!(gea_arg_3)) goto block21;
{
bool v2;
v2 = ((b4) > (0));
if (!(v2)) goto block21;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
}
block21:
return;
}
}
}
block4:
return;
}
void gea_body_fn_decl_f18_2694(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, long long gea_arg_2, bool gea_arg_3) {
return gea_body_fn_decl_f18_2694_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
void gea_body_fn_decl_f18_2839_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2) {

if ((gea_arg_1) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_1) >= (gea_arg_0->activeLength));
if (v0) goto block4;
{
double b0;
double b1;
long long b2;
double b3;
double b4;
b0 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f3_3938(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_1905(gea_arg_0, (b0), (b1)));
b3 = ((b2) + (gea_arg_1));
b4 = (gea_body_fn_decl_f7_40((gea_arg_2), (0.1), (1)));
if (!(((gea_arg_0->stepEnabled->elementAt((b3)))) == 1LL)) goto block12;
{
bool v1;
double v24;
v24 = std::fabs(static_cast<double>(((gea_arg_0->stepLevel->elementAtIndex((b3))) - (b4))));
v1 = (v24 < (0.0001));
if (!(v1)) goto block12;
return;
}
block12:
gea_arg_0->stepEnabled->setElementIntegerAtIndex((b3), (1));
gea_arg_0->stepLevel->setElementAtIndex((b3), (b4));
gea_this->modScratch->setElementAtIndex(0, (gea_arg_1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, (1));
return;
}
}
block4:
return;
}
void gea_body_fn_decl_f18_2839(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2) {
return gea_body_fn_decl_f18_2839_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
void gea_body_fn_decl_f18_2972_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2) {

if ((gea_arg_1) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_1) >= (gea_arg_0->activeLength));
if (v0) goto block4;
{
double v1;
double b0;
double b1;
long long b2;
double b3;
b0 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f3_3938(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_1905(gea_arg_0, (b0), (b1)));
b3 = ((b2) + (gea_arg_1));
if (!((gea_arg_2) < (0))) goto block8;
v1 = (-(1));
goto block9;
block8:
{
double v20;
v20 = gea_body_fn_decl_f7_40((gea_arg_2), (0.05), (1));
v1 = v20;
}
block9:
{
double b4;
double v25;
b4 = v1;
v25 = std::fabs(static_cast<double>(((gea_arg_0->stepGateOverride->elementAt((b3))) - (b4))));
if (!(v25 < (0.0001))) goto block12;
return;
block12:
gea_arg_0->stepGateOverride->setElement((b3), (b4));
if (!((b4) >= (0))) goto block18;
{
bool v2;
v2 = ((b4) <= (0.4));
if (!(v2)) goto block18;
gea_arg_0->stepTie->setElement((b3), (0));
}
block18:
gea_body_fn_decl_f1_129((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b2), (gea_arg_0->activeLength));
gea_this->modScratch->setElementAtIndex(0, (gea_arg_1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, (1));
return;
}
}
}
block4:
return;
}
void gea_body_fn_decl_f18_2972(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2) {
return gea_body_fn_decl_f18_2972_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
void gea_body_fn_decl_f18_3137_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, long long gea_arg_1) {
double v0;
long long b0;
double b1;
bool b2;
b0 = gea_arg_1;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
b1 = (gea_arg_0->selectedBank);
b2 = ((gea_arg_0->stereoMode) == (3));
if (!(b2)) goto block2;
v0 = (gea_arg_0->editingChannel);
goto block3;
block2:
v0 = (0);
block3:
{
double b3;
long long b4;
double b5;
b3 = v0;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f3_1905(gea_arg_0, (b1), (b3)));
b5 = (gea_arg_0->activeLength);
if (!(((b0)) == 0LL)) goto block5;
gea_body_fn_decl_f4_224((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b4), (b5));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (b1), (b3));
goto block6;
block5:
if (!(((b0)) == 1LL)) goto block8;
gea_body_fn_decl_f4_318((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b4), (b5));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (b1), (b3));
goto block6;
block8:
if (!(((b0)) == 2LL)) goto block11;
gea_body_fn_decl_f4_424((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b4), (b5));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (b1), (b3));
goto block6;
block11:
if (!(((b0)) == 3LL)) goto block14;
gea_body_fn_decl_f4_516((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b4), (b5), (-(1)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (b1), (b3));
goto block6;
block14:
if (!(((b0)) == 4LL)) goto block17;
gea_body_fn_decl_f4_516((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b4), (b5), (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (b1), (b3));
goto block6;
block17:
if (!(((b0)) == 5LL)) goto block20;
gea_body_fn_decl_f4_775((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b4), (b5));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (b1), (b3));
goto block6;
block20:
if (!(((b0)) == 6LL)) goto block23;
{
gea::Ref<gea::TypedArray<uint8_t>> v79;
gea::Ref<gea::TypedArray<uint8_t>> v80;
gea::Ref<gea::TypedArray<uint8_t>> v81;
gea::Ref<gea::TypedArray<double>> v82;
gea::Ref<gea::TypedArray<double>> v83;
long long v84;
gea::Ref<gea::TypedArray<uint8_t>> v86;
gea::Ref<gea::TypedArray<uint8_t>> v87;
gea::Ref<gea::TypedArray<uint8_t>> v88;
gea::Ref<gea::TypedArray<double>> v89;
gea::Ref<gea::TypedArray<double>> v90;
long long v91;
v79 = gea_arg_0->stepEnabled;
v80 = gea_arg_0->stepTie;
v81 = gea_arg_0->stepRatchet;
v82 = gea_arg_0->stepLevel;
v83 = gea_arg_0->stepGateOverride;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v84 = gea_body_fn_decl_f3_1905(gea_arg_0, (0), (0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_1513(std::move(v79), std::move(v80), std::move(v81), std::move(v82), std::move(v83), v84, (gea_body_fn_decl_f3_1905(gea_arg_0, (1), (0))));
v86 = gea_arg_0->stepEnabled;
v87 = gea_arg_0->stepTie;
v88 = gea_arg_0->stepRatchet;
v89 = gea_arg_0->stepLevel;
v90 = gea_arg_0->stepGateOverride;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v91 = gea_body_fn_decl_f3_1905(gea_arg_0, (0), (1));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_1513(std::move(v86), std::move(v87), std::move(v88), std::move(v89), std::move(v90), v91, (gea_body_fn_decl_f3_1905(gea_arg_0, (1), (1))));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (1), (0));
if (!(b2)) goto block6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (1), (1));
goto block6;
}
block23:
if (!(((b0)) == 7LL)) goto block29;
{
gea::Ref<gea::TypedArray<uint8_t>> v96;
gea::Ref<gea::TypedArray<uint8_t>> v97;
gea::Ref<gea::TypedArray<uint8_t>> v98;
gea::Ref<gea::TypedArray<double>> v99;
gea::Ref<gea::TypedArray<double>> v100;
long long v101;
gea::Ref<gea::TypedArray<uint8_t>> v103;
gea::Ref<gea::TypedArray<uint8_t>> v104;
gea::Ref<gea::TypedArray<uint8_t>> v105;
gea::Ref<gea::TypedArray<double>> v106;
gea::Ref<gea::TypedArray<double>> v107;
long long v108;
v96 = gea_arg_0->stepEnabled;
v97 = gea_arg_0->stepTie;
v98 = gea_arg_0->stepRatchet;
v99 = gea_arg_0->stepLevel;
v100 = gea_arg_0->stepGateOverride;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v101 = gea_body_fn_decl_f3_1905(gea_arg_0, (1), (0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_1513(std::move(v96), std::move(v97), std::move(v98), std::move(v99), std::move(v100), v101, (gea_body_fn_decl_f3_1905(gea_arg_0, (0), (0))));
v103 = gea_arg_0->stepEnabled;
v104 = gea_arg_0->stepTie;
v105 = gea_arg_0->stepRatchet;
v106 = gea_arg_0->stepLevel;
v107 = gea_arg_0->stepGateOverride;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v108 = gea_body_fn_decl_f3_1905(gea_arg_0, (1), (1));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_1513(std::move(v103), std::move(v104), std::move(v105), std::move(v106), std::move(v107), v108, (gea_body_fn_decl_f3_1905(gea_arg_0, (0), (1))));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (0), (0));
if (!(b2)) goto block6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (0), (1));
goto block6;
}
block29:
if (!(((b0)) == 8LL)) goto block35;
{
gea::Ref<gea::TypedArray<uint8_t>> v113;
gea::Ref<gea::TypedArray<uint8_t>> v114;
gea::Ref<gea::TypedArray<uint8_t>> v115;
gea::Ref<gea::TypedArray<double>> v116;
gea::Ref<gea::TypedArray<double>> v117;
long long v118;
gea::Ref<gea::TypedArray<uint8_t>> v120;
gea::Ref<gea::TypedArray<uint8_t>> v121;
gea::Ref<gea::TypedArray<uint8_t>> v122;
gea::Ref<gea::TypedArray<double>> v123;
gea::Ref<gea::TypedArray<double>> v124;
long long v125;
v113 = gea_arg_0->stepEnabled;
v114 = gea_arg_0->stepTie;
v115 = gea_arg_0->stepRatchet;
v116 = gea_arg_0->stepLevel;
v117 = gea_arg_0->stepGateOverride;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v118 = gea_body_fn_decl_f3_1905(gea_arg_0, (0), (0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_1617(std::move(v113), std::move(v114), std::move(v115), std::move(v116), std::move(v117), v118, (gea_body_fn_decl_f3_1905(gea_arg_0, (1), (0))));
v120 = gea_arg_0->stepEnabled;
v121 = gea_arg_0->stepTie;
v122 = gea_arg_0->stepRatchet;
v123 = gea_arg_0->stepLevel;
v124 = gea_arg_0->stepGateOverride;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v125 = gea_body_fn_decl_f3_1905(gea_arg_0, (0), (1));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f4_1617(std::move(v120), std::move(v121), std::move(v122), std::move(v123), std::move(v124), v125, (gea_body_fn_decl_f3_1905(gea_arg_0, (1), (1))));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (0), (0));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (1), (0));
if (!(b2)) goto block6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (0), (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (1), (1));
goto block6;
}
block35:
if (!(((b0)) == 9LL)) goto block41;
{
long long v138;
v138 = gea_body_fn_decl_f4_1212((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b4), (b5), (gea_arg_0->randomSeed));
gea_arg_0->randomSeed = v138;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (b1), (b3));
goto block6;
}
block41:
if (!(((b0)) == 10LL)) goto block44;
gea_body_fn_decl_f4_1003_stable_borrow(static_cast<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0->stepEnabled), static_cast<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0->stepTie), static_cast<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0->stepRatchet), static_cast<gea::Ref<gea::TypedArray<double>>>(gea_arg_0->stepLevel), static_cast<gea::Ref<gea::TypedArray<double>>>(gea_arg_0->stepGateOverride), (b4), (b5), (5));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (b1), (b3));
goto block6;
block44:
if (!(((b0)) == 11LL)) goto block6;
gea_body_fn_decl_f4_1003_stable_borrow(static_cast<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0->stepEnabled), static_cast<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0->stepTie), static_cast<gea::Ref<gea::TypedArray<uint8_t>>>(gea_arg_0->stepRatchet), static_cast<gea::Ref<gea::TypedArray<double>>>(gea_arg_0->stepLevel), static_cast<gea::Ref<gea::TypedArray<double>>>(gea_arg_0->stepGateOverride), (b4), (b5), (7));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2104_stable_borrow(gea_this, gea_arg_0, (b1), (b3));
block6:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
return;
}
}
void gea_body_fn_decl_f18_3137(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, long long gea_arg_1) {
return gea_body_fn_decl_f18_3137_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1));
}
long long gea_body_fn_decl_f18_3808_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& , double gea_arg_0, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_1) {
long long b3;
double b4;
long long b0;
long long v3;
double v4;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f3_3921(gea_arg_1));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f3_3831(gea_arg_1));
b0 = (0);
v3 = b3;
v4 = b4;
block1:
if (!(((b0)) < 16LL)) goto block5;
{
long long b2;
b2 = (v3 + (b0));
if (!((b2) >= gea::integerBoundGreaterEqual(v4))) goto block8;
block2:
b0 = ((b0) + 1);
goto block1;
block8:
{
double b1;
b1 = (gea_body_fn_decl_f19_1778((b0)));
if (!((gea_arg_0) >= (b1))) goto block2;
{
bool v0;
v0 = ((gea_arg_0) <= ((b1) + (54)));
if (!(v0)) goto block2;
return (b2);
}
}
}
block5:
return (-(1));
}
long long gea_body_fn_decl_f18_3808(const gea::Ref<gea_class_decl_f18_646>& gea_this, double gea_arg_0, gea::Ref<gea_class_decl_f3_1320> gea_arg_1) {
return gea_body_fn_decl_f18_3808_stable_borrow(gea_this, std::move(gea_arg_0), gea_arg_1);
}
void gea_body_fn_decl_f18_3889_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1) {

if ((gea_arg_1) < (0)) goto block4;
{
bool v0;
v0 = ((gea_arg_1) >= (gea_arg_0->activeLength));
if (v0) goto block4;
if (!(((gea_arg_0->stepDragPaintedMask->elementAt((gea_arg_1)))) != 0LL)) goto block9;
return;
block9:
{
double b0;
double b1;
long long b2;
double b3;
gea_arg_0->stepDragPaintedMask->setElementIntegerAtIndex((gea_arg_1), (1));
b0 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f3_3938(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f3_1905(gea_arg_0, (b0), (b1)));
b3 = (gea_arg_0->stepDragPaintTarget);
if (!((b3) != (0))) goto block15;
{
bool v1;
v1 = ((gea_arg_0->stepLevel->elementAtIndex(((b2) + (gea_arg_1)))) < (0.1));
if (!(v1)) goto block15;
gea_arg_0->stepLevel->setElementAtIndex(((b2) + (gea_arg_1)), (0.85));
}
block15:
{
double b4;
b4 = (gea_body_fn_decl_f1_437((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b2), (gea_arg_0->activeLength), (gea_arg_1), (b3), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, (b4));
return;
}
}
}
block4:
return;
}
void gea_body_fn_decl_f18_3889(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1) {
return gea_body_fn_decl_f18_3889_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1));
}
void gea_body_fn_decl_f18_4034_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
double v0;
if (!((gea_arg_3).has_value())) goto block2;
v0 = ((*gea_arg_3));
goto block3;
block2:
v0 = (0);
block3:
{
double b1;
long long b2;
double v51;
b1 = v0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b2 = (gea_body_fn_decl_f18_1223_stable_borrow(gea_this, (gea_arg_1), (gea_arg_2), gea_arg_0));
gea_arg_0->pressedTarget = (b2);
gea_arg_0->hoverTarget = (b2);
v51 = gea_arg_0->openOverlay;
if (!(v51 != (0))) goto block6;
{
bool v1;
bool v54;
v54 = ((b2)) == 0LL;
if (!(v54)) goto block8;
v1 = v54;
goto block9;
block8:
v1 = (((b2)) == 560LL);
block9:
if (v1) goto block13;
{
bool v2;
v2 = (((b2)) == 590LL);
if (v2) goto block13;
{
bool v3;
bool v59;
v59 = v51 == (1);
if (!(v59)) goto block17;
v3 = (((b2)) >= 500LL);
goto block18;
block17:
v3 = v59;
block18:
if (!(v3)) goto block24;
{
bool v4;
v4 = ((b2) < (static_cast<long long>((500)) + (16)));
if (!(v4)) goto block24;
{
long long b3;
b3 = ((b2) - (500));
gea_arg_0->presetIndex = (b3);
gea_arg_0->presetModified = (0);
gea_arg_0->openOverlay = (0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_436(gea_arg_0->events, (b3), (static_cast<double>((b3)) / static_cast<double>((static_cast<long long>((16)) - (1)))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
}
}
block24:
{
bool v5;
bool v72;
v72 = v51 == (3);
if (!(v72)) goto block26;
v5 = (((b2)) >= 530LL);
goto block27;
block26:
v5 = v72;
block27:
if (!(v5)) goto block33;
{
bool v6;
v6 = ((b2) < (static_cast<long long>((530)) + (12)));
if (!(v6)) goto block33;
{
long long b4;
b4 = ((b2) - (530));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_3137_stable_borrow(gea_this, gea_arg_0, (b4));
gea_arg_0->openOverlay = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
}
}
block33:
if (!(v51 == (2))) goto block39;
{
bool v7;
double v82;
v82 = gea_arg_0->popoverStepIndex;
v7 = (v82 >= (0));
if (!(v7)) goto block39;
{
double b5;
double v84;
long long v85;
double b6;
double b7;
b5 = v82;
v84 = b5;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v85 = gea_body_fn_decl_f3_3921(gea_arg_0);
b6 = (gea_body_fn_decl_f7_40((v84 - v85), (0), (static_cast<long long>((16)) - (1))));
b7 = (gea_body_fn_decl_f19_1847((b6)));
if (!(((b2)) == 561LL)) goto block42;
{
long long v8;
double b8;
double b9;
long long b10;
long long v101;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
b8 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b9 = (gea_body_fn_decl_f3_3938(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b10 = (gea_body_fn_decl_f3_1905(gea_arg_0, (b8), (b9)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v101 = gea_body_fn_decl_f3_4248(gea_arg_0, (b8), (b9), (b5));
if (!((v101) != 0LL)) goto block44;
v8 = (0);
goto block45;
block44:
v8 = (1);
block45:
{
long long b11;
b11 = v8;
if (!(((b11)) != 0LL)) goto block51;
{
bool v9;
v9 = ((gea_arg_0->stepLevel->elementAt(((b10) + (b5)))) < (0.1));
if (!(v9)) goto block51;
gea_arg_0->stepLevel->setElement(((b10) + (b5)), (0.85));
}
block51:
{
double b12;
b12 = (gea_body_fn_decl_f1_437((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b10), (gea_arg_0->activeLength), (b5), (b11), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, (b12));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
}
}
}
block42:
if (!(((b2)) == 562LL)) goto block54;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2374_stable_borrow(gea_this, gea_arg_0, (b5), (true));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
block54:
if (!(((b2)) == 563LL)) goto block57;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2244_stable_borrow(gea_this, gea_arg_0, (b5), (true));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
block57:
if (!(((b2)) == 564LL)) goto block60;
{
double b13;
long long b14;
double b15;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
gea_arg_0->popoverDragControl = (1);
b13 = ((b7) + (68));
b14 = (static_cast<long long>((252)) - (114));
b15 = (gea_body_fn_decl_f7_16((((gea_arg_1) - (b13)) / (b14))));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2839_stable_borrow(gea_this, gea_arg_0, (b5), ((0.1) + (gea::float64Product((b15) * (0.9)))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
}
block60:
if (!(((b2)) == 565LL)) goto block63;
{
double b16;
long long b17;
double b18;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
gea_arg_0->popoverDragControl = (2);
b16 = ((b7) + (68));
b17 = (static_cast<long long>((252)) - (134));
b18 = (gea_body_fn_decl_f7_16((((gea_arg_1) - (b16)) / (b17))));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2972_stable_borrow(gea_this, gea_arg_0, (b5), ((0.05) + (gea::float64Product((b18) * (0.95)))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
}
block63:
if (!(((b2)) == 566LL)) goto block66;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2972_stable_borrow(gea_this, gea_arg_0, (b5), (-(1)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
block66:
if (!(((b2)) >= 570LL)) goto block39;
{
bool v10;
v10 = ((b2) < (static_cast<long long>((570)) + (4)));
if (!(v10)) goto block39;
{
long long b19;
b19 = (((b2) - (570)) + (1));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2694_stable_borrow(gea_this, gea_arg_0, (b5), (b19), (true));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
}
}
}
}
block39:
return;
}
}
}
block13:
gea_arg_0->openOverlay = (0);
gea_arg_0->popoverStepIndex = (-(1));
gea_arg_0->popoverDragControl = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
}
block6:
if (!(((b2)) == 0LL)) goto block75;
return;
block75:
if (((b2)) == 1LL) goto block79;
{
bool v11;
v11 = (((b2)) == 2LL);
if (v11) goto block79;
if (!(((b2)) == 3LL)) goto block87;
gea_arg_0->openOverlay = (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
block87:
if (!(((b2)) == 4LL)) goto block90;
if (!((gea_arg_0->presetModified) != (0))) goto block93;
{
double v188;
gea_arg_0->presetModified = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
v188 = gea_arg_0->presetIndex;
gea_body_fn_decl_f16_436(gea_arg_0->events, v188, (v188 / (static_cast<long long>((16)) - (1))));
}
block93:
return;
block90:
if (((b2)) == 5LL) goto block97;
{
bool v13;
v13 = (((b2)) == 6LL);
if (v13) goto block97;
if (!(((b2)) == 7LL)) goto block105;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2907(gea_arg_0);
return;
block105:
if (!(((b2)) == 8LL)) goto block108;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2986(gea_arg_0);
return;
block108:
if (!(((b2)) == 9LL)) goto block111;
{
long long v15;
if (!((gea_arg_0->bypass) != (0))) goto block113;
v15 = (0);
goto block114;
block113:
v15 = (1);
block114:
{
long long v16;
gea_arg_0->bypass = v15;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3469(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
if (!((gea_arg_0->bypass) != (0))) goto block116;
v16 = (1);
goto block117;
block116:
v16 = (0);
block117:
gea_body_fn_decl_f16_295(gea_arg_0->events, (100), v16);
return;
}
}
block111:
if (!(((b2)) == 10LL)) goto block120;
gea_arg_0->openOverlay = (4);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
block120:
if (!(((b2)) == 11LL)) goto block123;
{
long long v17;
if (!((gea_arg_0->syncEnabled) != (0))) goto block125;
v17 = (0);
goto block126;
block125:
v17 = (1);
block126:
gea_arg_0->syncEnabled = v17;
if (!((gea_arg_0->syncEnabled) == (0))) goto block129;
gea_arg_0->hostSyncActive = (0);
gea_arg_0->effectiveBpm = (gea_arg_0->internalBpm);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
block129:
{
long long v18;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
if (!((gea_arg_0->syncEnabled) != (0))) goto block131;
v18 = (1);
goto block132;
block131:
v18 = (0);
block132:
gea_body_fn_decl_f16_295(gea_arg_0->events, (101), v18);
return;
}
}
block123:
if (!(((b2)) == 13LL)) goto block135;
if (!((gea_arg_0->syncEnabled) == (0))) goto block138;
{
double b20;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b20 = (gea_body_fn_decl_f3_3075(gea_arg_0, (gea_arg_0->uiTimeMs)));
if (!((b20) > (0))) goto block141;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_295(gea_arg_0->events, (102), (((b20) - (30)) / (270)));
block141:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
}
block138:
return;
block135:
if (!(((b2)) == 12LL)) goto block144;
if (!((gea_arg_0->hostSyncActive) != (0))) goto block147;
return;
block147:
{
bool v232;
v232 = gea_body_fn_decl_f10_31((b1), (4));
if (!(v232)) goto block150;
{
long long b21;
b21 = (120);
gea_arg_0->internalBpm = (b21);
gea_arg_0->effectiveBpm = (b21);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_295(gea_arg_0->events, (102), (static_cast<double>(((b21) - (30))) / static_cast<double>((270))));
return;
}
block150:
{
long long v19;
double b22;
bool v247;
b22 = (gea_body_fn_decl_f7_16((((gea_arg_0->internalBpm) - (30)) / (270))));
gea_arg_0->activeDragKnob = (100);
gea_arg_0->dragStartY = (gea_arg_2);
gea_arg_0->dragLastY = (gea_arg_2);
gea_arg_0->dragStartValue = (b22);
gea_arg_0->dragCurrentValue = (b22);
v247 = gea_body_fn_decl_f10_31((b1), (1));
if (!(v247)) goto block152;
v19 = (1);
goto block153;
block152:
v19 = (0);
block153:
gea_arg_0->dragFineActive = v19;
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_235(gea_arg_0->events, (102));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
return;
}
}
block144:
{
bool v20;
bool v249;
v249 = ((b2)) == 14LL;
if (!(v249)) goto block155;
v20 = v249;
goto block156;
block155:
v20 = (((b2)) == 16LL);
block156:
if (v20) goto block160;
{
bool v21;
v21 = (((b2)) == 15LL);
if (v21) goto block160;
if (!(((b2)) >= 100LL)) goto block177;
{
bool v25;
v25 = ((b2) < (static_cast<long long>((100)) + (7)));
if (!(v25)) goto block177;
{
long long b23;
long long b24;
bool v264;
b23 = ((b2) - (100));
b24 = (gea_body_fn_decl_f18_588((b23)));
v264 = gea_body_fn_decl_f10_31((b1), (4));
if (!(v264)) goto block180;
{
double b25;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b25 = (gea_body_fn_decl_f3_4664(gea_arg_0, (b23)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_arg_0, (b23), (b25));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_295(gea_arg_0->events, (b24), (b25));
return;
}
block180:
{
long long v26;
double b26;
bool v279;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b26 = (gea_body_fn_decl_f3_4731(gea_arg_0, (b23)));
gea_arg_0->activeDragKnob = (b23);
gea_arg_0->dragStartY = (gea_arg_2);
gea_arg_0->dragLastY = (gea_arg_2);
gea_arg_0->dragStartValue = (b26);
gea_arg_0->dragCurrentValue = (b26);
v279 = gea_body_fn_decl_f10_31((b1), (1));
if (!(v279)) goto block182;
v26 = (1);
goto block183;
block182:
v26 = (0);
block183:
gea_arg_0->dragFineActive = v26;
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_235(gea_arg_0->events, (b24));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
return;
}
}
}
block177:
if (!(((b2)) >= 40LL)) goto block189;
{
bool v27;
v27 = ((b2) < (static_cast<long long>((40)) + (4)));
if (!(v27)) goto block189;
{
long long b27;
b27 = ((b2) - (40));
if (!((gea_arg_0->shapeId) != (b27))) goto block192;
gea_arg_0->shapeId = (b27);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_295(gea_arg_0->events, (109), (static_cast<double>((b27)) / static_cast<double>((static_cast<long long>((4)) - (1)))));
block192:
return;
}
}
block189:
if (((b2)) == 17LL) goto block196;
{
bool v28;
v28 = (((b2)) == 18LL);
if (v28) goto block196;
if (((b2)) == 19LL) goto block214;
{
bool v31;
v31 = (((b2)) == 20LL);
if (v31) goto block214;
if (!(((b2)) >= 50LL)) goto block228;
{
bool v33;
v33 = ((b2) < (static_cast<long long>((50)) + (4)));
if (!(v33)) goto block228;
{
long long b28;
b28 = ((b2) - (50));
if (!((gea_arg_0->stereoMode) != (b28))) goto block231;
gea_arg_0->stereoMode = (b28);
if (!(((b28)) != 3LL)) goto block234;
gea_arg_0->editingChannel = (0);
block234:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_295(gea_arg_0->events, (113), (static_cast<double>((b28)) / static_cast<double>((static_cast<long long>((4)) - (1)))));
block231:
return;
}
}
block228:
if (!(((b2)) == 21LL)) goto block237;
if (!((gea_arg_0->gridPage) != (0))) goto block240;
gea_arg_0->gridPage = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
block240:
return;
block237:
if (!(((b2)) == 22LL)) goto block243;
if (!((gea_arg_0->activeLength) > (16))) goto block249;
{
bool v34;
v34 = ((gea_arg_0->gridPage) != (1));
if (!(v34)) goto block249;
gea_arg_0->gridPage = (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
}
block249:
return;
block243:
if (!(((b2)) == 23LL)) goto block255;
{
bool v35;
v35 = ((gea_arg_0->stereoMode) == (3));
if (!(v35)) goto block255;
if (!((gea_arg_0->editingChannel) != (0))) goto block258;
gea_arg_0->editingChannel = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
block258:
return;
}
block255:
if (!(((b2)) == 24LL)) goto block264;
{
bool v36;
v36 = ((gea_arg_0->stereoMode) == (3));
if (!(v36)) goto block264;
if (!((gea_arg_0->editingChannel) != (1))) goto block267;
gea_arg_0->editingChannel = (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
block267:
return;
}
block264:
if (!(((b2)) == 25LL)) goto block270;
gea_arg_0->openOverlay = (3);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
block270:
if (!(((b2)) >= 60LL)) goto block276;
{
bool v37;
v37 = ((b2) < (static_cast<long long>((60)) + (6)));
if (!(v37)) goto block276;
{
long long b29;
b29 = ((b2) - (60));
if (!((gea_arg_0->chainMode) != (b29))) goto block279;
gea_arg_0->chainMode = (b29);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_295(gea_arg_0->events, (116), (static_cast<double>((b29)) / static_cast<double>((static_cast<long long>((6)) - (1)))));
block279:
return;
}
}
block276:
if (!(((b2)) == 26LL)) goto block282;
{
long long v38;
if (!((gea_arg_0->quantize) != (0))) goto block284;
v38 = (0);
goto block285;
block284:
v38 = (1);
block285:
{
long long v39;
gea_arg_0->quantize = v38;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
if (!((gea_arg_0->quantize) != (0))) goto block287;
v39 = (1);
goto block288;
block287:
v39 = (0);
block288:
gea_body_fn_decl_f16_295(gea_arg_0->events, (117), v39);
return;
}
}
block282:
if (!(((b2)) >= 300LL)) goto block294;
{
bool v40;
v40 = ((b2) < (static_cast<long long>((300)) + (16)));
if (!(v40)) goto block294;
{
long long v368;
long long b30;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v368 = gea_body_fn_decl_f3_3921(gea_arg_0);
b30 = (v368 + ((b2) - (300)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2244_stable_borrow(gea_this, gea_arg_0, (b30), (true));
return;
}
}
block294:
if (!(((b2)) >= 400LL)) goto block300;
{
bool v41;
v41 = ((b2) < (static_cast<long long>((400)) + (16)));
if (!(v41)) goto block300;
{
long long v378;
long long b31;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v378 = gea_body_fn_decl_f3_3921(gea_arg_0);
b31 = (v378 + ((b2) - (400)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2374_stable_borrow(gea_this, gea_arg_0, (b31), (true));
return;
}
}
block300:
if (!(((b2)) >= 200LL)) goto block306;
{
bool v42;
v42 = ((b2) < (static_cast<long long>((200)) + (16)));
if (!(v42)) goto block306;
{
long long v388;
long long b32;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v388 = gea_body_fn_decl_f3_3921(gea_arg_0);
b32 = (v388 + ((b2) - (200)));
if (!((b32) >= (gea_arg_0->activeLength))) goto block309;
return;
block309:
{
bool v396;
v396 = gea_body_fn_decl_f10_31((b1), (8));
if (!(v396)) goto block312;
gea_arg_0->openOverlay = (2);
gea_arg_0->popoverStepIndex = (b32);
gea_arg_0->popoverDragControl = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
block312:
{
bool v399;
v399 = gea_body_fn_decl_f10_31((b1), (2));
if (!(v399)) goto block315;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2374_stable_borrow(gea_this, gea_arg_0, (b32), (true));
return;
block315:
{
bool v402;
v402 = gea_body_fn_decl_f10_31((b1), (1));
if (!(v402)) goto block318;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2537_stable_borrow(gea_this, gea_arg_0, (b32));
return;
block318:
{
long long v43;
long long b33;
double v410;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b33 = (gea_body_fn_decl_f3_4444(gea_arg_0, (b32)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2894(gea_arg_0);
gea_arg_0->stepDragMode = (1);
gea_arg_0->stepDragStartStep = (b32);
gea_arg_0->stepDragStartX = (gea_arg_1);
gea_arg_0->stepDragStartY = (gea_arg_2);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v410 = gea_body_fn_decl_f3_4559(gea_arg_0, (b32));
gea_arg_0->stepDragStartLevel = v410;
if (!(((b33)) != 0LL)) goto block320;
v43 = (0);
goto block321;
block320:
v43 = (1);
block321:
{
long long b0;
gea_arg_0->stepDragPaintTarget = v43;
gea_arg_0->stepDragUndoPushed = (0);
b0 = (0);
block322:
if (!(((b0)) < 32LL)) goto block326;
gea_arg_0->stepDragPaintedMask->setElementIntegerAtIndex((b0), (0));
b0 = ((b0) + 1);
goto block322;
block326:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
}
}
}
}
}
}
}
block306:
return;
}
block214:
{
long long v32;
if (!(((b2)) == 20LL)) goto block218;
v32 = (1);
goto block219;
block218:
v32 = (-(1));
block219:
{
long long b34;
double b35;
b34 = v32;
b35 = (gea_body_fn_decl_f7_40(((gea_arg_0->stereoOffset) + (b34)), (0), (static_cast<long long>((32)) - (1))));
if (!((b35) != (gea_arg_0->stereoOffset))) goto block222;
gea_arg_0->stereoOffset = (b35);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_295(gea_arg_0->events, (114), ((b35) / (static_cast<long long>((32)) - (1))));
block222:
return;
}
}
}
block196:
{
long long v29;
if (!(((b2)) == 18LL)) goto block200;
v29 = (1);
goto block201;
block200:
v29 = (-(1));
block201:
{
long long b36;
double b37;
b36 = v29;
b37 = (gea_body_fn_decl_f7_40(((gea_arg_0->activeLength) + (b36)), (1), (32)));
if (!((b37) != (gea_arg_0->activeLength))) goto block204;
gea_arg_0->activeLength = (b37);
if (!((b37) <= (16))) goto block210;
{
bool v30;
v30 = ((gea_arg_0->gridPage) != (0));
if (!(v30)) goto block210;
gea_arg_0->gridPage = (0);
}
block210:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_295(gea_arg_0->events, (104), (((b37) - (1)) / (static_cast<long long>((32)) - (1))));
block204:
return;
}
}
}
block160:
{
long long v24;
if (((b2)) == 14LL) goto block169;
{
bool v23;
bool v455;
v455 = ((b2)) == 15LL;
if (!(v455)) goto block167;
{
bool v457;
v457 = gea_body_fn_decl_f10_31((b1), (1));
v23 = v457;
goto block168;
}
block167:
v23 = v455;
block168:
{
bool v22;
v22 = v23;
if (v22) goto block169;
v24 = (1);
goto block171;
}
}
block169:
v24 = (-(1));
block171:
{
long long b38;
double b39;
b38 = v24;
b39 = (gea::remainder((((gea_arg_0->divisionIndex) + (b38)) + (14)), (14)));
gea_arg_0->divisionIndex = (b39);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_295(gea_arg_0->events, (103), ((b39) / (static_cast<long long>((14)) - (1))));
return;
}
}
}
}
block97:
{
long long v14;
if (!(((b2)) == 6LL)) goto block101;
v14 = (1);
goto block102;
block101:
v14 = (0);
block102:
{
long long b40;
b40 = v14;
gea_arg_0->selectedBank = (b40);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_409(gea_arg_0->events, (b40));
return;
}
}
}
block79:
{
long long v12;
if (!(((b2)) == 2LL)) goto block83;
v12 = (1);
goto block84;
block83:
v12 = (-(1));
block84:
{
long long b41;
double b42;
b41 = v12;
b42 = (gea::remainder((((gea_arg_0->presetIndex) + (b41)) + (16)), (16)));
gea_arg_0->presetIndex = (b42);
gea_arg_0->presetModified = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_436(gea_arg_0->events, (b42), ((b42) / (static_cast<long long>((16)) - (1))));
return;
}
}
}
}
void gea_body_fn_decl_f18_4034(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
return gea_body_fn_decl_f18_4034_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
void gea_body_fn_decl_f18_6451_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
double v0;
if (!((gea_arg_3).has_value())) goto block2;
v0 = ((*gea_arg_3));
goto block3;
block2:
v0 = (0);
block3:
{
bool v1;
double b0;
bool v16;
b0 = v0;
v16 = (gea_arg_0->openOverlay) == (2);
if (!(v16)) goto block5;
v1 = ((gea_arg_0->popoverDragControl) != (0));
goto block6;
block5:
v1 = v16;
block6:
if (!(v1)) goto block12;
{
bool v2;
double v19;
v19 = gea_arg_0->popoverStepIndex;
v2 = (v19 >= (0));
if (!(v2)) goto block12;
{
double b1;
double v21;
long long v22;
double b2;
double b3;
double v28;
b1 = v19;
v21 = b1;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v22 = gea_body_fn_decl_f3_3921(gea_arg_0);
b2 = (gea_body_fn_decl_f7_40((v21 - v22), (0), (static_cast<long long>((16)) - (1))));
b3 = (gea_body_fn_decl_f19_1847((b2)));
v28 = gea_arg_0->popoverDragControl;
if (!(v28 == (1))) goto block14;
{
double b4;
b4 = (gea_body_fn_decl_f7_16((((gea_arg_1) - ((b3) + (68))) / (static_cast<long long>((252)) - (114)))));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2839_stable_borrow(gea_this, gea_arg_0, (b1), ((0.1) + (gea::float64Product((b4) * (0.9)))));
goto block15;
}
block14:
if (!(v28 == (2))) goto block15;
{
double b5;
b5 = (gea_body_fn_decl_f7_16((((gea_arg_1) - ((b3) + (68))) / (static_cast<long long>((252)) - (134)))));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2972_stable_borrow(gea_this, gea_arg_0, (b1), ((0.05) + (gea::float64Product((b5) * (0.95)))));
}
block15:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
return;
}
}
block12:
if (!((gea_arg_0->activeDragKnob) >= (0))) goto block21;
{
long long v3;
bool b6;
b6 = (gea_body_fn_decl_f10_31((b0), (1)));
if (!(b6)) goto block23;
v3 = (1);
goto block24;
block23:
v3 = (0);
block24:
{
long long v4;
double b7;
gea_arg_0->dragFineActive = v3;
b7 = ((gea_arg_0->dragLastY) - (gea_arg_2));
gea_arg_0->dragLastY = (gea_arg_2);
if (!((gea_arg_0->activeDragKnob) == (100))) goto block26;
v4 = (220);
goto block27;
block26:
v4 = (160);
block27:
{
long long b8;
double v64;
double v68;
double b9;
double v72;
b8 = v4;
v64 = gea_arg_0->dragCurrentValue;
v68 = gea_body_fn_decl_f10_51((b7), (b8), (b6));
b9 = (gea_body_fn_decl_f7_16((v64 + v68)));
gea_arg_0->dragCurrentValue = (b9);
v72 = gea_arg_0->activeDragKnob;
if (!(v72 == (100))) goto block29;
{
double v78;
double b10;
double v83;
v78 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product(((30) + (gea::float64Product((b9) * (270)))) * (10)))));
b10 = (v78 / (10));
v83 = std::fabs(static_cast<double>(((gea_arg_0->internalBpm) - (b10))));
if (!(v83 > (0.0001))) goto block36;
gea_arg_0->internalBpm = (b10);
if (!((gea_arg_0->hostSyncActive) == (0))) goto block35;
gea_arg_0->effectiveBpm = (b10);
block35:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_254(gea_arg_0->events, (102), (((b10) - (30)) / (270)));
goto block36;
}
block29:
{
double b11;
double b12;
double v97;
b11 = v72;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b12 = (gea_body_fn_decl_f3_4731(gea_arg_0, (b11)));
v97 = std::fabs(static_cast<double>(((b12) - (b9))));
if (!(v97 > (0.00001))) goto block38;
{
long long v102;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_arg_0, (b11), (b9));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
v102 = gea_body_fn_decl_f18_588((b11));
gea_body_fn_decl_f16_254(gea_arg_0->events, v102, (b9));
goto block36;
}
block38:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
}
block36:
return;
}
}
}
block21:
if (!((gea_arg_0->stepDragMode) != (0))) goto block45;
{
bool v5;
v5 = ((gea_arg_0->stepDragStartStep) >= (0));
if (!(v5)) goto block45;
{
double b13;
double b14;
long long b15;
b13 = (std::fabs(static_cast<double>(((gea_arg_1) - (gea_arg_0->stepDragStartX)))));
b14 = (std::fabs(static_cast<double>(((gea_arg_2) - (gea_arg_0->stepDragStartY)))));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b15 = (gea_body_fn_decl_f18_3808_stable_borrow(gea_this, (gea_arg_1), gea_arg_0));
if (!((gea_arg_0->stepDragMode) == (1))) goto block48;
{
bool v6;
bool v121;
v121 = ((b15)) >= 0LL;
if (!(v121)) goto block50;
v6 = ((b15) != (gea_arg_0->stepDragStartStep));
goto block51;
block50:
v6 = v121;
block51:
if (v6) goto block58;
{
bool v8;
bool v126;
v126 = (b13) >= (8);
if (!(v126)) goto block56;
v8 = ((b13) >= (gea::float64Product((b14) * (1.15))));
goto block57;
block56:
v8 = v126;
block57:
{
bool v7;
v7 = v8;
if (v7) goto block58;
if (!((b14) >= (6))) goto block48;
{
bool v9;
v9 = ((b14) > (b13));
if (!(v9)) goto block48;
gea_arg_0->stepDragMode = (3);
gea_arg_0->stepDragUndoPushed = (1);
goto block48;
}
}
}
block58:
gea_arg_0->stepDragMode = (2);
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_3889_stable_borrow(gea_this, gea_arg_0, (gea_arg_0->stepDragStartStep));
if (!(((b15)) >= 0LL)) goto block63;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_3889_stable_borrow(gea_this, gea_arg_0, (b15));
block63:
gea_arg_0->stepDragUndoPushed = (1);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
return;
}
block48:
{
double v140;
v140 = gea_arg_0->stepDragMode;
if (!(v140 == (2))) goto block72;
if (!(((b15)) >= 0LL)) goto block75;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_3889_stable_borrow(gea_this, gea_arg_0, (b15));
block75:
return;
block72:
if (!(v140 == (3))) goto block78;
{
long long v10;
double b16;
bool v150;
b16 = ((gea_arg_0->stepDragStartY) - (gea_arg_2));
v150 = gea_body_fn_decl_f10_31((b0), (1));
if (!(v150)) goto block80;
v10 = (360);
goto block81;
block80:
v10 = (100);
block81:
{
double v11;
long long b17;
double v151;
b17 = v10;
v151 = gea_arg_0->stepDragStartLevel;
if (!(v151 < (0.1))) goto block83;
v11 = (0.85);
goto block84;
block83:
v11 = v151;
block84:
{
double b18;
double b19;
b18 = v11;
b19 = (gea_body_fn_decl_f7_40(((b18) + ((b16) / (b17))), (0.1), (1)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_2839_stable_borrow(gea_this, gea_arg_0, (gea_arg_0->stepDragStartStep), (b19));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
return;
}
}
}
block78:
return;
}
}
}
block45:
{
long long b20;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b20 = (gea_body_fn_decl_f18_1223_stable_borrow(gea_this, (gea_arg_1), (gea_arg_2), gea_arg_0));
if (!((b20) != (gea_arg_0->hoverTarget))) goto block87;
gea_arg_0->hoverTarget = (b20);
if (!((gea_arg_0->openOverlay) != (0))) goto block89;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
goto block87;
block89:
if (!(((b20)) >= 100LL)) goto block95;
{
bool v12;
v12 = ((b20) < (static_cast<long long>((100)) + (7)));
if (!(v12)) goto block95;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
goto block87;
}
block95:
if (!(((b20)) >= 200LL)) goto block98;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3511(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
goto block87;
block98:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3380(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
block87:
return;
}
}
}
void gea_body_fn_decl_f18_6451(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, gea::Optional<double> gea_arg_3) {
return gea_body_fn_decl_f18_6451_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
void gea_body_fn_decl_f18_7229_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0) {

if (!((gea_arg_0->popoverDragControl) != (0))) goto block3;
gea_arg_0->popoverDragControl = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
block3:
{
double v4;
v4 = gea_arg_0->activeDragKnob;
if (!(v4 >= (0))) goto block6;
{
double b0;
b0 = v4;
gea_arg_0->activeDragKnob = (-(1));
gea_arg_0->dragFineActive = (0);
if (!((b0) == (100))) goto block8;
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_276(gea_arg_0->events, (102));
goto block9;
block8:
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_276(gea_arg_0->events, (gea_body_fn_decl_f18_588((b0))));
block9:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
}
block6:
{
double v11;
v11 = gea_arg_0->stepDragMode;
if (!(v11 != (0))) goto block12;
if (!(v11 == (1))) goto block17;
{
bool v0;
double v14;
v14 = gea_arg_0->stepDragStartStep;
v0 = (v14 >= (0));
if (!(v0)) goto block17;
{
double b1;
double b2;
double b3;
long long b4;
double b5;
b1 = v14;
b2 = (gea_arg_0->selectedBank);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b3 = (gea_body_fn_decl_f3_3938(gea_arg_0));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f3_1905(gea_arg_0, (b2), (b3)));
b5 = (gea_arg_0->stepDragPaintTarget);
if (!((b5) != (0))) goto block23;
{
bool v1;
v1 = ((gea_arg_0->stepLevel->elementAt(((b4) + (b1)))) < (0.1));
if (!(v1)) goto block23;
gea_arg_0->stepLevel->setElement(((b4) + (b1)), (0.85));
}
block23:
{
double b6;
b6 = (gea_body_fn_decl_f1_437((gea_arg_0->stepEnabled), (gea_arg_0->stepTie), (gea_arg_0->stepRatchet), (gea_arg_0->stepLevel), (gea_arg_0->stepGateOverride), (b4), (gea_arg_0->activeLength), (b1), (b5), (gea_this->modScratch)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_1922_stable_borrow(gea_this, gea_arg_0, (b6));
if (!((b6) > (0))) goto block27;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
goto block27;
}
}
}
block17:
if (!((gea_arg_0->stepDragUndoPushed) != (0))) goto block27;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_2832(gea_arg_0);
block27:
gea_arg_0->stepDragMode = (0);
gea_arg_0->stepDragStartStep = (-(1));
gea_arg_0->stepDragUndoPushed = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3553(gea_arg_0);
block12:
if (!((gea_arg_0->pressedTarget) != (0))) goto block33;
gea_arg_0->pressedTarget = (0);
block33:
return;
}
}
}
void gea_body_fn_decl_f18_7229(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0) {
return gea_body_fn_decl_f18_7229_stable_borrow(gea_this, gea_arg_0);
}
void gea_body_fn_decl_f18_7525_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0) {

if (!((gea_arg_0->stepDragMode) == (1))) goto block3;
gea_arg_0->stepDragMode = (0);
gea_arg_0->stepDragStartStep = (-(1));
gea_arg_0->stepDragUndoPushed = (0);
block3:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_7229_stable_borrow(gea_this, gea_arg_0);
if (!((gea_arg_0->hoverTarget) != (0))) goto block6;
gea_arg_0->hoverTarget = (0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3352(gea_arg_0);
block6:
return;
}
void gea_body_fn_decl_f18_7525(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0) {
return gea_body_fn_decl_f18_7525_stable_borrow(gea_this, gea_arg_0);
}
void gea_body_fn_decl_f18_7590_stable_borrow(const gea::Ref<gea_class_decl_f18_646>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {

if (!((gea_arg_0->openOverlay) != (0))) goto block3;
return;
block3:
{
long long v0;
long long b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f18_1223_stable_borrow(gea_this, (gea_arg_1), (gea_arg_2), gea_arg_0));
if (!((gea_arg_3) < (0))) goto block5;
v0 = (1);
goto block6;
block5:
{
long long v1;
if (!((gea_arg_3) > (0))) goto block8;
v1 = (-(1));
goto block9;
block8:
v1 = (0);
block9:
v0 = v1;
}
block6:
{
long long b1;
b1 = v0;
if (!(((b1)) == 0LL)) goto block12;
return;
block12:
if (!(((b0)) >= 100LL)) goto block18;
{
bool v2;
v2 = ((b0) < (static_cast<long long>((100)) + (7)));
if (!(v2)) goto block18;
{
long long b2;
long long b3;
double b4;
double b5;
double v35;
b2 = ((b0) - (100));
b3 = (gea_body_fn_decl_f18_588((b2)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b4 = (gea_body_fn_decl_f3_4731(gea_arg_0, (b2)));
b5 = (gea_body_fn_decl_f7_16(((b4) + (gea::float64Product((b1) * (0.05))))));
v35 = std::fabs(static_cast<double>(((b5) - (b4))));
if (!(v35 > (0.000001))) goto block21;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(gea_arg_0, (b2), (b5));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_235(gea_arg_0->events, (b3));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_254(gea_arg_0->events, (b3), (b5));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_276(gea_arg_0->events, (b3));
block21:
return;
}
}
block18:
if (!(((b0)) == 12LL)) goto block27;
{
bool v3;
v3 = ((gea_arg_0->hostSyncActive) == (0));
if (!(v3)) goto block27;
{
double v50;
double b6;
double v55;
v50 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>(((gea_arg_0->internalBpm) + (b1))));
b6 = (gea_body_fn_decl_f7_40(v50, (30), (300)));
v55 = std::fabs(static_cast<double>(((b6) - (gea_arg_0->internalBpm))));
if (!(v55 > (0.0001))) goto block27;
{
double b7;
gea_arg_0->internalBpm = (b6);
gea_arg_0->effectiveBpm = (b6);
b7 = (((b6) - (30)) / (270));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3710(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3413(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3693(gea_arg_0);
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_235(gea_arg_0->events, (102));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_254(gea_arg_0->events, (102), (b7));
if (!(static_cast<bool>(gea_arg_0->events))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_276(gea_arg_0->events, (102));
}
}
}
block27:
return;
}
}
}
void gea_body_fn_decl_f18_7590(const gea::Ref<gea_class_decl_f18_646>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
return gea_body_fn_decl_f18_7590_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f11_143(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_151(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_159(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_167(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_175(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_183(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_191(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_199(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f11_207(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<uint32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<uint32_t>> gea_body_fn_decl_f11_215(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<uint32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f11_223(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<int32_t>> gea_body_fn_decl_f11_231(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<int32_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((2048)))));
}
gea::Ref<gea::TypedArray<uint8_t>> gea_body_fn_decl_f11_239(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((16384)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_252(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((4096)))));
}
gea::Ref<gea::TypedArray<double>> gea_body_fn_decl_f11_260(const gea::Ref<gea_class_decl_f11_115>& ) {

return (gea::makeRef<gea::TypedArray<double>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((4096)))));
}
void gea_body_fn_decl_f11_508(const gea::Ref<gea_class_decl_f11_115>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (1), (0), (0), (b1), (b2), (0), (0), (0), (b0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_539(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_1;
b1 = gea_arg_3;
b2 = gea_arg_4;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (2), (gea_arg_0), (b0), (gea_arg_2), (b1), (0), (0), (0), (b2), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_616(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (4), (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (0), (0), (gea_arg_5), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_656(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (5), (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (gea_arg_5), (0), (gea_arg_6), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_699(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {

if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (6), (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_2), (gea_arg_2), (0), (0), (gea_arg_3), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_733(const gea::Ref<gea_class_decl_f11_115>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, double gea_arg_3, long long gea_arg_4) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_4;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (7), (b0), (b1), (gea_arg_2), (gea_arg_2), (gea_arg_2), (gea_arg_3), (0), (b2), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_770(const gea::Ref<gea_class_decl_f11_115>& gea_this, long long gea_arg_0, long long gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, long long gea_arg_6) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (8), (b0), (b1), (gea_arg_2), (gea_arg_5), (gea_arg_3), (gea_arg_4), (0), (b2), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_813(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, long long gea_arg_5) {
long long b0;
b0 = gea_arg_5;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (9), (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (0), (0), (b0), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_853(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5, long long gea_arg_6, long long gea_arg_7) {
double v0;
long long b0;
long long b1;
long long b2;
long long b3;
long long b4;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_3;
b3 = gea_arg_6;
b4 = gea_arg_7;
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
double b5;
b5 = v0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (11), (gea_arg_0), (b0), (b1), (b2), (b5), (gea_arg_5), (0), (b3), (b4), (0), (0));
return;
}
}
void gea_body_fn_decl_f11_989(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, long long gea_arg_1, double gea_arg_2, long long gea_arg_3) {
long long b0;
long long b1;
b0 = gea_arg_1;
b1 = gea_arg_3;
if (!(((b0)) < 2LL)) goto block3;
return;
block3:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (12), (gea_arg_0), (b0), (gea_arg_2), (0), (0), (0), (0), (b1), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_1029(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, long long gea_arg_1, long long gea_arg_2) {
long long b0;
long long b1;
b0 = gea_arg_1;
b1 = gea_arg_2;
if (!(((b0)) < 3LL)) goto block3;
return;
block3:
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_320(gea_this, (13), (gea_arg_0), (b0), (0), (0), (0), (0), (0), (b1), (0), (0), (0));
return;
}
void gea_body_fn_decl_f11_1066_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_this, const std::string& gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6) {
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
if (!((gea_this->textArenaUsed) >= (16384))) goto block14;
gea_this->textOverflowCount = ((gea_this->textOverflowCount) + (1));
goto block11;
block14:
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
gea_body_fn_decl_f11_320(gea_this, (10), (gea_arg_1), (gea_arg_2), (gea_arg_3), (0), (b3), (b4), (0), (gea_arg_4), (0), (b5), (b1));
return;
}
}
}
void gea_body_fn_decl_f11_1066(const gea::Ref<gea_class_decl_f11_115>& gea_this, std::string gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, gea::Optional<double> gea_arg_5, gea::Optional<double> gea_arg_6) {
return gea_body_fn_decl_f11_1066_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), std::move(gea_arg_6));
}
void gea_body_fn_decl_f12_59_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, const std::string& gea_arg_5, const std::string& gea_arg_6, bool gea_arg_7, bool gea_arg_8, bool gea_arg_9, gea::Optional<bool> gea_arg_10, gea::Optional<bool> gea_arg_11) {
bool v0;
long long b6;
long long b7;
long long b8;
b6 = gea_arg_1;
b7 = gea_arg_2;
b8 = gea_arg_3;
if (!((gea_arg_10).has_value())) goto block2;
v0 = ((*gea_arg_10));
goto block3;
block2:
v0 = (false);
block3:
{
bool v1;
bool b9;
b9 = v0;
if (!((gea_arg_11).has_value())) goto block5;
v1 = ((*gea_arg_11));
goto block6;
block5:
v1 = (false);
block6:
{
double v2;
bool b10;
b10 = v1;
if (!((gea_arg_4) < (0))) goto block8;
v2 = (0);
goto block9;
block8:
{
double v3;
if (!((gea_arg_4) > (1))) goto block11;
v3 = (1);
goto block12;
block11:
v3 = (gea_arg_4);
block12:
v2 = v3;
}
block9:
{
double v4;
double b11;
double b12;
double b13;
double b14;
long long v51;
b11 = v2;
b12 = (gea_global_decl_f12_40);
b13 = ((gea_global_decl_f12_40) + (gea_global_decl_f12_51));
b14 = ((gea_global_decl_f12_40) + (gea::float64Product((b11) * (gea_global_decl_f12_51))));
v51 = b8;
if (!(gea_arg_7)) goto block14;
v4 = (6.5);
goto block15;
block14:
v4 = (5);
block15:
{
double v5;
double b15;
b15 = (v51 + v4);
if (!(gea_arg_7)) goto block17;
v5 = (3.4);
goto block18;
block17:
v5 = (2.6);
block18:
{
long long v6;
double b16;
b16 = v5;
if (!(b9)) goto block20;
v6 = (2980880639);
goto block21;
block20:
{
long long v7;
if (!(gea_arg_9)) goto block23;
v7 = (4287249919);
goto block24;
block23:
v7 = (4083819007);
block24:
v6 = v7;
}
block21:
{
long long v8;
long long b17;
b17 = v6;
if (!(gea_arg_7)) goto block26;
v8 = (9);
goto block27;
block26:
v8 = (5);
block27:
{
double v9;
long long b18;
double b19;
double v60;
b18 = v8;
b19 = ((b15) + (2.5));
v60 = b15;
if (!(gea_arg_7)) goto block29;
v9 = (5.5);
goto block30;
block29:
v9 = (4.2);
block30:
{
double b20;
long long b0;
long long v63;
long long v64;
long long v65;
double v66;
long long v67;
double v68;
long long v69;
double v70;
long long v71;
long long v72;
b20 = (v60 + v9);
b0 = (0);
v63 = b18;
v64 = b18;
v65 = v64 - (1);
v66 = b12;
v67 = b6;
v68 = b19;
v69 = b7;
v70 = b19;
v71 = b6;
v72 = b7;
block31:
if (!((b0) < v63)) goto block35;
{
bool v10;
double b3;
double b4;
double b5;
bool v85;
b3 = (v66 + (gea::float64Product((static_cast<double>((b0)) / static_cast<double>(v65)) * (gea_global_decl_f12_51))));
b4 = (gea::host::Math::detail::cos_invoke(nullptr, static_cast<double>((b3))));
b5 = (gea::host::Math::detail::sin_invoke(nullptr, static_cast<double>((b3))));
v85 = ((b0)) == 0LL;
if (!(v85)) goto block37;
v10 = v85;
goto block38;
block37:
v10 = ((b0) == ((b18) - (1)));
block38:
{
bool v11;
if (!(v10)) goto block40;
v11 = v10;
goto block41;
block40:
v11 = (((b0) * (2)) == ((b18) - (1)));
block41:
{
double v12;
bool b1;
double v97;
double v100;
double v101;
b1 = v11;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v97 = v67 + (gea::float64Product((b4) * v68));
v100 = v69 + (gea::float64Product((b5) * v70));
v101 = b4;
if (!(b1)) goto block43;
v12 = ((b20) + (1));
goto block44;
block43:
v12 = (b20);
block44:
{
double v13;
double v107;
double v108;
v107 = v71 + (gea::float64Product(v101 * v12));
v108 = b5;
if (!(b1)) goto block46;
v13 = ((b20) + (1));
goto block47;
block46:
v13 = (b20);
block47:
{
double v14;
double v114;
v114 = v72 + (gea::float64Product(v108 * v13));
if (!(b1)) goto block49;
v14 = (1.2);
goto block50;
block49:
v14 = (0.9);
block50:
gea_body_fn_decl_f11_813(gea_arg_0, v97, v100, v107, v114, v14, (2980880639));
b0 = ((b0) + 1);
goto block31;
}
}
}
}
}
block35:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_770(gea_arg_0, (b6), (b7), (b15), (b12), (b13), (b16), (3637890303));
if (!(!(b9))) goto block53;
if (!(b10)) goto block55;
{
double b21;
b21 = ((b12) + (gea::float64Product((0.5) * (gea_global_decl_f12_51))));
if (!((b11) > (0.504))) goto block57;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_770(gea_arg_0, (b6), (b7), (b15), (b21), (b14), ((b16) + (0.3)), (b17));
goto block53;
block57:
if (!((b11) < (0.496))) goto block53;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_770(gea_arg_0, (b6), (b7), (b15), (b14), (b21), ((b16) + (0.3)), (b17));
goto block53;
}
block55:
if (!((b11) > (0.004))) goto block53;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_770(gea_arg_0, (b6), (b7), (b15), (b12), (b14), ((b16) + (0.3)), (b17));
block53:
{
long long v15;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_0, (b6), ((b7) + (1.5)), ((b8) + (0.5)), (3402021887));
if (!(b9)) goto block67;
v15 = (3637890303);
goto block68;
block67:
{
long long v17;
if (gea_arg_9) goto block72;
{
bool v16;
v16 = (gea_arg_8);
if (v16) goto block72;
v17 = (623389439);
goto block74;
}
block72:
v17 = (791885567);
block74:
v15 = v17;
}
block68:
{
long long v18;
long long b22;
b22 = v15;
if (!(gea_arg_9)) goto block76;
v18 = (4287249919);
goto block77;
block76:
{
long long v19;
if (!(gea_arg_8)) goto block79;
v19 = (4083819007);
goto block80;
block79:
v19 = (909786623);
block80:
v18 = v19;
}
block77:
{
double v21;
long long b23;
long long v175;
long long v176;
long long v177;
b23 = v18;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_0, (b6), (b7), (b8), (b22));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v175 = b6;
v176 = b7;
v177 = b8;
if (gea_arg_9) goto block84;
{
bool v20;
v20 = (gea_arg_8);
if (v20) goto block84;
v21 = (1.1);
goto block86;
}
block84:
v21 = (1.6);
block86:
{
long long v22;
long long v181;
long long v182;
long long v183;
gea_body_fn_decl_f11_733(gea_arg_0, v175, v176, v177, v21, (b23));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v181 = b6;
v182 = b7;
v183 = b8;
if (!(gea_arg_7)) goto block88;
v22 = (4);
goto block89;
block88:
v22 = (3);
block89:
{
double v23;
double b24;
long long b25;
double b26;
double b27;
double v198;
double v203;
double v208;
double v213;
gea_body_fn_decl_f11_733(gea_arg_0, v181, v182, (v183 - v22), (1), (438116351));
b24 = (gea::float64Product((b8) * (0.25)));
b25 = ((b8) - (3));
b26 = (gea::host::Math::detail::cos_invoke(nullptr, static_cast<double>((b14))));
b27 = (gea::host::Math::detail::sin_invoke(nullptr, static_cast<double>((b14))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v198 = (b6) + (gea::float64Product((b26) * (b24)));
v203 = (b7) + (gea::float64Product((b27) * (b24)));
v208 = (b6) + (gea::float64Product((b26) * (b25)));
v213 = (b7) + (gea::float64Product((b27) * (b25)));
if (!(gea_arg_7)) goto block91;
v23 = (2.6);
goto block92;
block91:
v23 = (2);
block92:
{
long long v24;
if (!(b9)) goto block94;
v24 = (1549755391);
goto block95;
block94:
{
long long v25;
if (!(gea_arg_9)) goto block97;
v25 = (4287249919);
goto block98;
block97:
v25 = (4059031807);
block98:
v24 = v25;
}
block95:
gea_body_fn_decl_f11_813(gea_arg_0, v198, v203, v208, v213, v23, v24);
if (!(gea_arg_7)) goto block104;
{
bool v26;
v26 = (!(b9));
if (!(v26)) goto block104;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_0, ((b6) + (gea::float64Product((b26) * ((b8) - (4.2))))), ((b7) + (gea::float64Product((b27) * ((b8) - (4.2))))), (1.7), (b17));
}
block104:
{
long long v27;
long long v235;
v235 = (b7) - (b8);
if (!(gea_arg_7)) goto block106;
v27 = (15);
goto block107;
block106:
v27 = (12);
block107:
{
long long v28;
long long b28;
long long v240;
b28 = (v235 - v27);
v240 = (b7) + (b8);
if (!(gea_arg_7)) goto block109;
v28 = (20);
goto block110;
block109:
v28 = (17);
block110:
{
long long v29;
long long b29;
long long v243;
long long v244;
b29 = (v240 + v28);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v243 = b6;
v244 = b28;
if (!(gea_arg_7)) goto block112;
v29 = (10);
goto block113;
block112:
v29 = (9);
block113:
{
long long v30;
if (!(gea_arg_9)) goto block115;
v30 = (4287249919);
goto block116;
block115:
v30 = (1549755391);
block116:
{
double v31;
long long v249;
long long v250;
{ auto&& v247 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_5, v243, v244, v29, v30, v247, v247);
}
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v249 = b6;
v250 = b29;
if (!(gea_arg_7)) goto block118;
v31 = (11);
goto block119;
block118:
v31 = (9.5);
block119:
{
long long v32;
if (!(b9)) goto block121;
v32 = (1549755391);
goto block122;
block121:
v32 = (623323647);
block122:
{ auto&& v253 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_6, v249, v250, v31, v32, v253, v253);
}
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
void gea_body_fn_decl_f12_59(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, double gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, bool gea_arg_7, bool gea_arg_8, bool gea_arg_9, gea::Optional<bool> gea_arg_10, gea::Optional<bool> gea_arg_11) {
return gea_body_fn_decl_f12_59_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, gea_arg_6, std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10), std::move(gea_arg_11));
}
void gea_body_fn_decl_f15_39_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, bool gea_arg_6, bool gea_arg_7, bool gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11, gea::Optional<bool> gea_arg_12, gea::Optional<double> gea_arg_13) {
double v0;
long long b0;
long long b1;
b0 = gea_arg_3;
b1 = gea_arg_4;
if (!((gea_arg_9).has_value())) goto block2;
v0 = ((*gea_arg_9));
goto block3;
block2:
v0 = (4083819007);
block3:
{
double v1;
double b2;
b2 = v0;
if (!((gea_arg_10).has_value())) goto block5;
v1 = ((*gea_arg_10));
goto block6;
block5:
v1 = (10);
block6:
{
double v2;
double b3;
b3 = v1;
if (!((gea_arg_11).has_value())) goto block8;
v2 = ((*gea_arg_11));
goto block9;
block8:
v2 = (4);
block9:
{
bool v3;
double b4;
b4 = v2;
if (!((gea_arg_12).has_value())) goto block11;
v3 = ((*gea_arg_12));
goto block12;
block11:
v3 = (false);
block12:
{
double v4;
bool b5;
b5 = v3;
if (!((gea_arg_13).has_value())) goto block14;
v4 = ((*gea_arg_13));
goto block15;
block14:
v4 = (0);
block15:
{
long long v5;
double b6;
b6 = v4;
if (!(b5)) goto block17;
v5 = (623389439);
goto block18;
block17:
v5 = (4075874815);
block18:
{
long long v6;
double b7;
b7 = v5;
if (!(b5)) goto block20;
v6 = (909786623);
goto block21;
block20:
v6 = (3402021887);
block21:
{
long long v7;
double b8;
b8 = v6;
if (!(b5)) goto block23;
v7 = (4059031807);
goto block24;
block23:
v7 = (623323647);
block24:
{
long long b9;
b9 = v7;
if (!(gea_arg_6)) goto block26;
{
double v8;
if (!(gea_arg_8)) goto block28;
v8 = (3410957055);
goto block29;
block28:
v8 = (b2);
block29:
b7 = v8;
b8 = (b2);
b9 = (4059031807);
goto block30;
}
block26:
if (!(gea_arg_8)) goto block32;
{
long long v9;
if (!(b5)) goto block34;
v9 = (909786623);
goto block35;
block34:
v9 = (3637890303);
block35:
b7 = v9;
b8 = (b2);
goto block30;
}
block32:
if (!(gea_arg_7)) goto block30;
{
long long v10;
if (!(b5)) goto block41;
v10 = (791885567);
goto block42;
block41:
v10 = (3823097087);
block42:
b7 = v10;
b8 = (b2);
}
block30:
{
bool b10;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_0, (gea_arg_1), (gea_arg_2), (b0), (b1), (b4), (b7));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_0, (gea_arg_1), (gea_arg_2), (b0), (b1), (b4), (1), (b8));
b10 = ((b6) != (0));
if (!(b10)) goto block45;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_0, ((gea_arg_1) + (9)), ((gea_arg_2) + (gea::float64Product((b1) * (0.5)))), (2.8), (b6));
block45:
{
double v11;
if (!(b10)) goto block47;
v11 = (((gea_arg_1) + (gea::float64Product((b0) * (0.5)))) + (4));
goto block48;
block47:
v11 = ((gea_arg_1) + (gea::float64Product((b0) * (0.5))));
block48:
{
double b11;
b11 = v11;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v77 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_5, (b11), (((gea_arg_2) + (gea::float64Product((b1) * (0.5)))) + (gea::float64Product((b3) * (0.34)))), (b3), (b9), v77, v77);
}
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
void gea_body_fn_decl_f15_39(gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, bool gea_arg_6, bool gea_arg_7, bool gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<double> gea_arg_11, gea::Optional<bool> gea_arg_12, gea::Optional<double> gea_arg_13) {
return gea_body_fn_decl_f15_39_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, std::move(gea_arg_6), std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10), std::move(gea_arg_11), std::move(gea_arg_12), std::move(gea_arg_13));
}
void gea_body_fn_decl_f15_282_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, bool gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<double> gea_arg_8) {
double v0;
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_3;
b3 = gea_arg_4;
if (!((gea_arg_7).has_value())) goto block2;
v0 = ((*gea_arg_7));
goto block3;
block2:
v0 = (10);
block3:
{
double v1;
double b4;
b4 = v0;
if (!((gea_arg_8).has_value())) goto block5;
v1 = ((*gea_arg_8));
goto block6;
block5:
v1 = (4);
block6:
{
long long v2;
double b5;
long long v9;
long long v10;
long long v11;
long long v12;
double v13;
b5 = v1;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v9 = b0;
v10 = b1;
v11 = b2;
v12 = b3;
v13 = b5;
if (!(gea_arg_6)) goto block8;
v2 = (3823097087);
goto block9;
block8:
v2 = (3637890303);
block9:
{
long long v3;
long long v15;
long long v16;
long long v17;
long long v18;
double v19;
gea_body_fn_decl_f11_616(gea_arg_0, v9, v10, v11, v12, v13, v2);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v15 = b0;
v16 = b1;
v17 = b2;
v18 = b3;
v19 = b5;
if (!(gea_arg_6)) goto block11;
v3 = (4083819007);
goto block12;
block11:
v3 = (3402021887);
block12:
{
long long v4;
double v24;
double v31;
double v32;
gea_body_fn_decl_f11_656(gea_arg_0, v15, v16, v17, v18, v19, (1), v3);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v24 = (b0) + (gea::float64Product((b2) * (0.5)));
v31 = ((b1) + (gea::float64Product((b3) * (0.5)))) + (gea::float64Product((b4) * (0.34)));
v32 = b4;
if (!(gea_arg_6)) goto block14;
v4 = (623323647);
goto block15;
block14:
v4 = (1549755391);
block15:
{ auto&& v34 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_5, v24, v31, v32, v4, v34, v34);
}
return;
}
}
}
}
}
void gea_body_fn_decl_f15_282(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, bool gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<double> gea_arg_8) {
return gea_body_fn_decl_f15_282_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, std::move(gea_arg_6), std::move(gea_arg_7), std::move(gea_arg_8));
}
void gea_body_fn_decl_f13_37_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, gea::Optional<bool> gea_arg_5, gea::Optional<double> gea_arg_6) {
bool v0;
long long b0;
long long b1;
long long b2;
b0 = gea_arg_2;
b1 = gea_arg_3;
b2 = gea_arg_4;
if (!((gea_arg_5).has_value())) goto block2;
v0 = ((*gea_arg_5));
goto block3;
block2:
v0 = (false);
block3:
{
double v1;
bool b3;
b3 = v0;
if (!((gea_arg_6).has_value())) goto block5;
v1 = ((*gea_arg_6));
goto block6;
block5:
v1 = (4);
block6:
{
long long v2;
double b4;
double v8;
long long v9;
long long v10;
long long v11;
double v12;
b4 = v1;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v8 = gea_arg_1;
v9 = b0;
v10 = b1;
v11 = b2;
v12 = b4;
if (!(b3)) goto block8;
v2 = (438116351);
goto block9;
block8:
v2 = (3637890303);
block9:
{
long long v3;
double v14;
long long v15;
long long v16;
long long v17;
double v18;
gea_body_fn_decl_f11_616(gea_arg_0, v8, v9, v10, v11, v12, v2);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v14 = gea_arg_1;
v15 = b0;
v16 = b1;
v17 = b2;
v18 = b4;
if (!(b3)) goto block11;
v3 = (909786623);
goto block12;
block11:
v3 = (3402021887);
block12:
gea_body_fn_decl_f11_656(gea_arg_0, v14, v15, v16, v17, v18, (1), v3);
return;
}
}
}
}
void gea_body_fn_decl_f13_37(gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, gea::Optional<bool> gea_arg_5, gea::Optional<double> gea_arg_6) {
return gea_body_fn_decl_f13_37_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), std::move(gea_arg_6));
}
void gea_body_fn_decl_f13_99_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, double gea_arg_1, long long gea_arg_2, double gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, bool gea_arg_6, bool gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<bool> gea_arg_11) {
bool v0;
long long b0;
long long b1;
b0 = gea_arg_2;
b1 = gea_arg_4;
if (!((gea_arg_8).has_value())) goto block2;
v0 = ((*gea_arg_8));
goto block3;
block2:
v0 = (false);
block3:
{
double v1;
bool b2;
b2 = v0;
if (!((gea_arg_9).has_value())) goto block5;
v1 = ((*gea_arg_9));
goto block6;
block5:
v1 = (4083819007);
block6:
{
double v2;
double b3;
b3 = v1;
if (!((gea_arg_10).has_value())) goto block8;
v2 = ((*gea_arg_10));
goto block9;
block8:
v2 = (9.5);
block9:
{
bool v3;
double b4;
b4 = v2;
if (!((gea_arg_11).has_value())) goto block11;
v3 = ((*gea_arg_11));
goto block12;
block11:
v3 = (false);
block12:
{
bool b5;
long long b6;
double b7;
long long b8;
double b9;
long long b10;
b5 = v3;
b6 = (2);
b7 = ((gea_arg_1) + (b6));
b8 = ((b0) + (b6));
b9 = ((gea_arg_3) - ((b6) * (2)));
b10 = ((b1) - ((b6) * (2)));
if (!(gea_arg_6)) goto block15;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_0, (b7), (b8), (b9), (b10), (3), (b3));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v50 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_5, ((gea_arg_1) + (gea::float64Product((gea_arg_3) * (0.5)))), (((b0) + (gea::float64Product((b1) * (0.5)))) + (gea::float64Product((b4) * (0.34)))), (b4), (4059031807), v50, v50);
}
return;
block15:
if (!(gea_arg_7)) goto block21;
{
bool v4;
v4 = (!(b2));
if (!(v4)) goto block21;
{
long long v5;
double v55;
long long v56;
double v57;
long long v58;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v55 = b7;
v56 = b8;
v57 = b9;
v58 = b10;
if (!(b5)) goto block23;
v5 = (623389439);
goto block24;
block23:
v5 = (3823097087);
block24:
gea_body_fn_decl_f11_616(gea_arg_0, v55, v56, v57, v58, (3), v5);
}
}
block21:
{
long long v6;
if (!(b2)) goto block26;
v6 = (3402021887);
goto block27;
block26:
{
long long v8;
if (!(b5)) goto block29;
{
long long v7;
if (!(gea_arg_7)) goto block31;
v7 = (4059031807);
goto block32;
block31:
v7 = (2762384895);
block32:
v8 = v7;
goto block33;
}
block29:
{
long long v9;
if (!(gea_arg_7)) goto block35;
v9 = (623323647);
goto block36;
block35:
v9 = (1549755391);
block36:
v8 = v9;
}
block33:
v6 = v8;
}
block27:
{
long long b11;
b11 = v6;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v77 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_5, ((gea_arg_1) + (gea::float64Product((gea_arg_3) * (0.5)))), (((b0) + (gea::float64Product((b1) * (0.5)))) + (gea::float64Product((b4) * (0.34)))), (b4), (b11), v77, v77);
}
return;
}
}
}
}
}
}
}
void gea_body_fn_decl_f13_99(gea::Ref<gea_class_decl_f11_115> gea_arg_0, double gea_arg_1, long long gea_arg_2, double gea_arg_3, long long gea_arg_4, std::string gea_arg_5, bool gea_arg_6, bool gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<double> gea_arg_9, gea::Optional<double> gea_arg_10, gea::Optional<bool> gea_arg_11) {
return gea_body_fn_decl_f13_99_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, std::move(gea_arg_6), std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10), std::move(gea_arg_11));
}
void gea_body_fn_decl_f9_27_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const std::string& gea_arg_5, const std::string& gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<bool> gea_arg_9, gea::Optional<double> gea_arg_10) {
double v0;
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_1;
b1 = gea_arg_2;
b2 = gea_arg_3;
b3 = gea_arg_4;
if (!((gea_arg_7).has_value())) goto block2;
v0 = ((*gea_arg_7));
goto block3;
block2:
v0 = (4059031807);
block3:
{
bool v1;
double b4;
b4 = v0;
if (!((gea_arg_8).has_value())) goto block5;
v1 = ((*gea_arg_8));
goto block6;
block5:
v1 = (false);
block6:
{
bool v2;
bool b5;
b5 = v1;
if (!((gea_arg_9).has_value())) goto block8;
v2 = ((*gea_arg_9));
goto block9;
block8:
v2 = (false);
block9:
{
double v3;
bool b6;
b6 = v2;
if (!((gea_arg_10).has_value())) goto block11;
v3 = ((*gea_arg_10));
goto block12;
block11:
v3 = (17);
block12:
{
long long v4;
double b7;
b7 = v3;
if (!(b6)) goto block14;
v4 = (1923642879);
goto block15;
block14:
{
long long v5;
if (!(b5)) goto block17;
v5 = (4083819007);
goto block18;
block17:
v5 = (909786623);
block18:
v4 = v5;
}
block15:
{
double v7;
long long b8;
long long v23;
long long v24;
long long v25;
long long v26;
b8 = v4;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_0, (b0), (b1), (b2), (b3), (4), (438116351));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v23 = b0;
v24 = b1;
v25 = b2;
v26 = b3;
if (b5) goto block22;
{
bool v6;
v6 = (b6);
if (v6) goto block22;
v7 = (1);
goto block24;
}
block22:
v7 = (1.3);
block24:
{
double v8;
bool b9;
gea_body_fn_decl_f11_656(gea_arg_0, v23, v24, v25, v26, (4), v7, (b8));
b9 = (((static_cast<double>(gea::runtime::string::utf16Length(gea_arg_6)))) > 0LL);
if (!(b9)) goto block26;
v8 = (((b1) + (gea::float64Product((b3) * (0.52)))) + (gea::float64Product((b7) * (0.14))));
goto block27;
block26:
v8 = (((b1) + (gea::float64Product((b3) * (0.5)))) + (gea::float64Product((b7) * (0.34))));
block27:
{
double b10;
b10 = v8;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v54 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_5, ((b0) + (gea::float64Product((b2) * (0.5)))), (b10), (b7), (b4), v54, v54);
}
if (!(b9)) goto block30;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v65 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_6, ((b0) + (gea::float64Product((b2) * (0.5)))), (((b1) + (b3)) - (5)), (7.5), (2762384895), v65, v65);
}
block30:
return;
}
}
}
}
}
}
}
}
void gea_body_fn_decl_f9_27(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, std::string gea_arg_5, std::string gea_arg_6, gea::Optional<double> gea_arg_7, gea::Optional<bool> gea_arg_8, gea::Optional<bool> gea_arg_9, gea::Optional<double> gea_arg_10) {
return gea_body_fn_decl_f9_27_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, gea_arg_6, std::move(gea_arg_7), std::move(gea_arg_8), std::move(gea_arg_9), std::move(gea_arg_10));
}
void gea_body_fn_decl_f8_21_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, gea::Optional<double> gea_arg_6) {
double v0;
long long b5;
long long b6;
long long b7;
long long b8;
b5 = gea_arg_1;
b6 = gea_arg_2;
b7 = gea_arg_3;
b8 = gea_arg_4;
if (!((gea_arg_6).has_value())) goto block2;
v0 = ((*gea_arg_6));
goto block3;
block2:
v0 = (16);
block3:
{
double v1;
double b9;
b9 = v0;
if (!((gea_arg_5) < (0))) goto block5;
v1 = (0);
goto block6;
block5:
{
double v2;
if (!((gea_arg_5) > (1))) goto block8;
v2 = (1);
goto block9;
block8:
v2 = (gea_arg_5);
block9:
v1 = v2;
}
block6:
{
double b10;
double b11;
double b12;
double b13;
double b14;
long long b0;
double v29;
long long v30;
double v31;
double v32;
double v33;
double v34;
double v35;
double v36;
long long v37;
long long v38;
double v39;
long long v40;
long long v41;
b10 = v1;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_0, (b5), (b6), (b7), (b8), (2), (438116351));
b11 = (1.5);
b12 = (1.5);
b13 = ((((b7) - (gea::float64Product((b11) * (2)))) - (gea::float64Product((b12) * ((b9) - (1))))) / (b9));
b14 = (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b10) * (b9))))));
b0 = (0);
v29 = b9;
v30 = b5;
v31 = b11;
v32 = v30 + v31;
v33 = b13;
v34 = b12;
v35 = v33 + v34;
v36 = b14;
v37 = b6;
v38 = v37 + (1);
v39 = b13;
v40 = b8;
v41 = v40 - (2);
block10:
if (!((b0) < gea::integerBoundLess(v29))) goto block14;
{
double b3;
bool b4;
long long b1;
b3 = (v32 + (gea::float64Product((b0) * v35)));
b4 = ((b0) < gea::integerBoundLess(v36));
b1 = (909786623);
if (!(b4)) goto block17;
{
double b2;
b2 = ((b0) / (b9));
if (!((b2) >= (0.82))) goto block19;
b1 = (4083819007);
goto block17;
block19:
if (!((b2) >= (0.62))) goto block22;
b1 = (4071441151);
goto block17;
block22:
b1 = (1923642879);
}
block17:
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_539(gea_arg_0, (b3), v38, v39, v41, (b1));
b0 = ((b0) + 1);
goto block10;
}
block14:
return;
}
}
}
void gea_body_fn_decl_f8_21(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, double gea_arg_5, gea::Optional<double> gea_arg_6) {
return gea_body_fn_decl_f8_21_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), std::move(gea_arg_6));
}
void gea_body_fn_decl_f6_39_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, const gea::Ref<gea::TypedArray<double>>& gea_arg_5, const gea::Ref<gea::TypedArray<double>>& gea_arg_6, long long gea_arg_7, bool gea_arg_8, const gea::Ref<gea::TypedArray<double>>& gea_arg_9, double gea_arg_10, double gea_arg_11, bool gea_arg_12, const std::string& gea_arg_13, const std::string& gea_arg_14, bool gea_arg_15) {
long long b14;
long long b15;
long long b16;
long long b17;
long long b18;
long long b19;
long long b20;
long long b21;
long long b22;
long long b23;
long long b24;
b14 = gea_arg_1;
b15 = gea_arg_2;
b16 = gea_arg_3;
b17 = gea_arg_4;
b18 = gea_arg_7;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_0, (b14), (b15), (b16), (b17), (4), (438116351));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_0, (b14), (b15), (b16), (b17), (4), (1), (909786623));
b19 = (10);
b20 = ((b14) + (b19));
b21 = ((b16) - ((b19) * (2)));
b22 = ((b15) + (20));
b23 = (((b15) + (b17)) - (8));
b24 = ((b23) - (b22));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_13, ((b14) + (10)), ((b15) + (13)), (8.5), (2762384895), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(((static_cast<double>(gea::runtime::string::utf16Length(gea_arg_14)))) > 0LL)) goto block3;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_0, gea_arg_14, (((b14) + (b16)) - (10)), ((b15) + (13)), (8.5), (2762384895), (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
block3:
{
double b25;
long long b10;
double v78;
long long v79;
long long v80;
long long v81;
long long v82;
b25 = ((b22) + (gea::float64Product((b24) * (0.5))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_813(gea_arg_0, (b20), (b22), ((b20) + (b21)), (b22), (0.75), (707670527));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_813(gea_arg_0, (b20), (b25), ((b20) + (b21)), (b25), (0.75), (707670527));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_813(gea_arg_0, (b20), (b23), ((b20) + (b21)), (b23), (1), (909786623));
b10 = (1);
v78 = gea_arg_10;
v79 = b20;
v80 = b21;
v81 = b22;
v82 = b23;
block4:
if (!((b10) < gea::integerBoundLess(v78))) goto block8;
{
double v0;
double b12;
bool b13;
double v92;
double v93;
b12 = (v79 + (gea::float64Product((gea_arg_9->elementAtIndex((b10))) * v80)));
b13 = (((gea::integerRemainder((b10), (4)))) == 0LL);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v92 = b12;
v93 = b12;
if (!(b13)) goto block10;
v0 = (1);
goto block11;
block10:
v0 = (0.7);
block11:
{
long long v1;
if (!(b13)) goto block13;
v1 = (1061505535);
goto block14;
block13:
v1 = (707670527);
block14:
gea_body_fn_decl_f11_813(gea_arg_0, v92, v81, v93, v82, v0, v1);
b10 = ((b10) + 1);
goto block4;
}
}
block8:
if (!(gea_arg_8)) goto block20;
{
bool v2;
v2 = (((b18)) >= 2LL);
if (!(v2)) goto block20;
{
double b26;
long long b27;
long long b5;
long long v104;
long long v105;
long long v106;
long long v107;
long long v108;
long long v109;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b26 = (gea_body_fn_decl_f11_920(gea_arg_0));
b27 = ((b18) - (1));
b5 = (0);
v104 = b18;
v105 = b20;
v106 = b27;
v107 = b21;
v108 = b23;
v109 = b24;
block21:
if (!((b5) < v104)) goto block25;
{
double v3;
double b8;
double b9;
b8 = (v105 + (gea::float64Product((static_cast<double>((b5)) / static_cast<double>(v106)) * v107)));
b9 = (gea_arg_6->elementAtIndex((b5)));
if (!((b9) < (0))) goto block27;
v3 = (0);
goto block28;
block27:
{
double v4;
if (!((b9) > (1))) goto block30;
v4 = (1);
goto block31;
block30:
v4 = (b9);
block31:
v3 = v4;
}
block28:
{
double b6;
double b7;
b6 = v3;
b7 = (v108 - (gea::float64Product((b6) * v109)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_929(gea_arg_0, (b8), (b7));
b5 = ((b5) + 1);
goto block21;
}
}
block25:
{
long long v5;
double v139;
long long v140;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_929(gea_arg_0, ((b20) + (b21)), (b23));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_929(gea_arg_0, (b20), (b23));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1029(gea_arg_0, (b26), ((b18) + (2)), (4071440944));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v139 = b26;
v140 = b18;
if (!(gea_arg_15)) goto block33;
v5 = (1061505535);
goto block34;
block33:
v5 = (4071441151);
block34:
gea_body_fn_decl_f11_989(gea_arg_0, v139, v140, (1.3), v5);
}
}
}
block20:
if (!(((b18)) >= 2LL)) goto block37;
{
double b28;
long long b29;
long long b0;
long long v147;
long long v148;
long long v149;
long long v150;
long long v151;
long long v152;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b28 = (gea_body_fn_decl_f11_920(gea_arg_0));
b29 = ((b18) - (1));
b0 = (0);
v147 = b18;
v148 = b20;
v149 = b29;
v150 = b21;
v151 = b23;
v152 = b24;
block38:
if (!((b0) < v147)) goto block42;
{
double v6;
double b3;
double b4;
b3 = (v148 + (gea::float64Product((static_cast<double>((b0)) / static_cast<double>(v149)) * v150)));
b4 = (gea_arg_5->elementAtIndex((b0)));
if (!((b4) < (0))) goto block44;
v6 = (0);
goto block45;
block44:
{
double v7;
if (!((b4) > (1))) goto block47;
v7 = (1);
goto block48;
block47:
v7 = (b4);
block48:
v6 = v7;
}
block45:
{
double b1;
double b2;
b1 = v6;
b2 = (v151 - (gea::float64Product((b1) * v152)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_929(gea_arg_0, (b3), (b2));
b0 = ((b0) + 1);
goto block38;
}
}
block42:
{
long long v8;
double v179;
long long v181;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_929(gea_arg_0, ((b20) + (b21)), (b23));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_929(gea_arg_0, (b20), (b23));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v179 = b28;
v181 = (b18) + (2);
if (!(gea_arg_15)) goto block50;
v8 = (1549755174);
goto block51;
block50:
v8 = (4083818808);
block51:
{
long long v9;
double v183;
long long v184;
gea_body_fn_decl_f11_1029(gea_arg_0, v179, v181, v8);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v183 = b28;
v184 = b18;
if (!(gea_arg_15)) goto block53;
v9 = (2762384895);
goto block54;
block53:
v9 = (4083819007);
block54:
gea_body_fn_decl_f11_989(gea_arg_0, v183, v184, (2), v9);
}
}
}
block37:
{
double v10;
if (!((gea_arg_11) < (0))) goto block56;
v10 = (0);
goto block57;
block56:
{
double v11;
if (!((gea_arg_11) > (1))) goto block59;
v11 = (1);
goto block60;
block59:
v11 = (gea_arg_11);
block60:
v10 = v11;
}
block57:
{
long long v12;
double b30;
double b31;
b30 = v10;
b31 = ((b20) + (gea::float64Product((b30) * (b21))));
if (!(gea_arg_12)) goto block62;
v12 = (4059031807);
goto block63;
block62:
v12 = (4287249919);
block63:
{
double v13;
long long b32;
double v197;
long long v199;
double v200;
long long v201;
b32 = v12;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v197 = b31;
v199 = (b22) - (2);
v200 = b31;
v201 = b23;
if (!(gea_arg_12)) goto block65;
v13 = (1.6);
goto block66;
block65:
v13 = (1.1);
block66:
{
double v14;
double v204;
long long v206;
gea_body_fn_decl_f11_813(gea_arg_0, v197, v199, v200, v201, v13, (b32));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v204 = b31;
v206 = (b22) - (2);
if (!(gea_arg_12)) goto block68;
v14 = (2.6);
goto block69;
block68:
v14 = (2);
block69:
{
long long v15;
if (!(gea_arg_12)) goto block71;
v15 = (4287249919);
goto block72;
block71:
v15 = (4083819007);
block72:
gea_body_fn_decl_f11_699(gea_arg_0, v204, v206, v14, v15);
return;
}
}
}
}
}
}
}
void gea_body_fn_decl_f6_39(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, gea::Ref<gea::TypedArray<double>> gea_arg_5, gea::Ref<gea::TypedArray<double>> gea_arg_6, long long gea_arg_7, bool gea_arg_8, gea::Ref<gea::TypedArray<double>> gea_arg_9, double gea_arg_10, double gea_arg_11, bool gea_arg_12, std::string gea_arg_13, std::string gea_arg_14, bool gea_arg_15) {
return gea_body_fn_decl_f6_39_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), gea_arg_5, gea_arg_6, std::move(gea_arg_7), std::move(gea_arg_8), gea_arg_9, std::move(gea_arg_10), std::move(gea_arg_11), std::move(gea_arg_12), gea_arg_13, gea_arg_14, std::move(gea_arg_15));
}
void gea_body_fn_decl_f17_47_stable_borrow(const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7) {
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
gea_body_fn_decl_f11_616(gea_arg_0, (b0), (b1), (b2), (b3), (b4), (b5));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_0, (b0), (b1), (b2), (b3), (b4), (1), (b6));
return;
}
void gea_body_fn_decl_f17_47(gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4, long long gea_arg_5, long long gea_arg_6, long long gea_arg_7) {
return gea_body_fn_decl_f17_47_stable_borrow(gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2), std::move(gea_arg_3), std::move(gea_arg_4), std::move(gea_arg_5), std::move(gea_arg_6), std::move(gea_arg_7));
}
std::string gea_body_fn_decl_f0_672_stable_borrow(const gea::Ref<gea_class_decl_f0_669>& , const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0) {
double v16;
v16 = gea_arg_0->activeDragKnob;
if (!(v16 == (100))) goto block3;
{
std::string v0;
if (!((gea_arg_0->dragFineActive) != (0))) goto block5;
gea::detail::assignString(v0, (" [FINE]"));
goto block6;
block5:
gea::detail::assignString(v0, (""));
block6:
{
std::string b0;
std::string v21;
gea::detail::assignString(b0, std::move(v0));
v21 = gea_body_fn_decl_f3_1123((gea_arg_0->internalBpm));
return (gea::concatStrings({("TEMPO "), v21, (" BPM"), b0, ("  |  DBL-CLICK: 120.0 BPM")}));
}
}
block3:
if (!(v16 >= (0))) goto block12;
{
bool v1;
v1 = (v16 < (7));
if (!(v1)) goto block12;
{
std::string v2;
double b1;
b1 = v16;
if (!((gea_arg_0->dragFineActive) != (0))) goto block14;
gea::detail::assignString(v2, (" [FINE]"));
goto block15;
block14:
gea::detail::assignString(v2, (""));
block15:
{
std::string b2;
std::string v28;
std::string v30;
gea::detail::assignString(b2, std::move(v2));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v28 = gea_body_fn_decl_f3_5301(gea_arg_0, (b1));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v30 = gea_body_fn_decl_f3_5174(gea_arg_0, (b1));
return (gea::appendedStrings(std::move(v28), {(" "), v30, b2, ("  |  SHIFT: FINE  |  DBL-CLICK: DEFAULT")}));
}
}
}
block12:
{
double v32;
v32 = gea_arg_0->stepDragMode;
if (!(v32 == (2))) goto block18;
{
std::string v3;
if (!((gea_arg_0->stepDragPaintTarget) != (0))) goto block20;
gea::detail::assignString(v3, ("PAINTING ACTIVE STEPS  |  RELEASE TO COMMIT"));
goto block21;
block20:
gea::detail::assignString(v3, ("ERASING STEPS  |  RELEASE TO COMMIT"));
block21:
return v3;
}
block18:
if (!(v32 == (3))) goto block27;
{
bool v4;
v4 = ((gea_arg_0->stepDragStartStep) >= (0));
if (!(v4)) goto block27;
{
double v40;
double b3;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v40 = gea_body_fn_decl_f3_4559(gea_arg_0, (gea_arg_0->stepDragStartStep));
b3 = (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product(v40 * (100))))));
return (gea::concatStrings({("STEP "), gea::host::detail::NumberText(static_cast<double>(((gea_arg_0->stepDragStartStep) + (1)))), (" LEVEL "), gea::host::detail::NumberText(static_cast<double>((b3))), ("%  |  SHIFT: FINE")}));
}
}
block27:
{
double b4;
b4 = (gea_arg_0->hoverTarget);
if (!((b4) >= (100))) goto block33;
{
bool v5;
v5 = (gea::integerBoundGreater((b4)) < (static_cast<long long>((100)) + (7)));
if (!(v5)) goto block33;
{
double b5;
std::string v56;
std::string v58;
b5 = ((b4) - (100));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v56 = gea_body_fn_decl_f3_5301(gea_arg_0, (b5));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v58 = gea_body_fn_decl_f3_5174(gea_arg_0, (b5));
return (gea::appendedStrings(std::move(v56), {(" "), v58, ("  |  DRAG: EDIT  |  SHIFT: FINE  |  DBL-CLICK: RESET")}));
}
}
block33:
if (!((b4) >= (200))) goto block39;
{
bool v6;
v6 = (gea::integerBoundGreater((b4)) < (static_cast<long long>((200)) + (16)));
if (!(v6)) goto block39;
{
std::string v7;
long long v65;
double b6;
double v70;
double b7;
long long b8;
long long v76;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v65 = gea_body_fn_decl_f3_3921(gea_arg_0);
b6 = (v65 + ((b4) - (200)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v70 = gea_body_fn_decl_f3_4559(gea_arg_0, (b6));
b7 = (gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product(v70 * (100))))));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b8 = (gea_body_fn_decl_f3_4538(gea_arg_0, (b6)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v76 = gea_body_fn_decl_f3_4444(gea_arg_0, (b6));
if (!((v76) != 0LL)) goto block41;
gea::detail::assignString(v7, (gea::concatStrings({("LVL "), gea::host::detail::NumberText(static_cast<double>((b7))), ("%")})));
goto block42;
block41:
gea::detail::assignString(v7, ("MUTED"));
block42:
{
std::string v8;
std::string b9;
gea::detail::assignString(b9, std::move(v7));
if (!(((b8)) > 1LL)) goto block44;
gea::detail::assignString(v8, (gea::concatStrings({(" x"), gea::host::detail::NumberText(static_cast<long long>((b8)))})));
goto block45;
block44:
gea::detail::assignString(v8, (""));
block45:
{
std::string b10;
gea::detail::assignString(b10, std::move(v8));
return (gea::concatStrings({("STEP "), gea::host::detail::NumberText(static_cast<double>(((b6) + (1)))), (": "), b9, b10, (" | DRAG: PAINT/LVL | R-CLICK: EDIT")}));
}
}
}
}
block39:
if (!((b4) >= (300))) goto block51;
{
bool v9;
v9 = (gea::integerBoundGreater((b4)) < (static_cast<long long>((300)) + (16)));
if (!(v9)) goto block51;
{
long long v92;
double b11;
std::string v103;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v92 = gea_body_fn_decl_f3_3921(gea_arg_0);
b11 = (v92 + ((b4) - (300)));
{ auto&& v101 = ((b11) + (1));
v103 = gea::concatStrings({("TIE BRIDGE "), gea::host::detail::NumberText(static_cast<double>(v101)), (" -> "), gea::host::detail::NumberText(static_cast<double>(((gea::remainder(v101, (gea_arg_0->activeLength))) + (1)))), (" | CLICK TO LINK / UNLINK")});
}
return v103;
}
}
block51:
if (!((b4) >= (400))) goto block57;
{
bool v10;
v10 = (gea::integerBoundGreater((b4)) < (static_cast<long long>((400)) + (16)));
if (!(v10)) goto block57;
{
long long v109;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v109 = gea_body_fn_decl_f3_3921(gea_arg_0);
return (gea::concatStrings({("STEP "), gea::host::detail::NumberText(static_cast<double>(((v109 + ((b4) - (400))) + (1)))), (" STACCATO | CLICK OR ALT+CLICK SHORT GATE")}));
}
}
block57:
if (!((b4) == (12))) goto block60;
{
std::string v11;
if (!((gea_arg_0->hostSyncActive) != (0))) goto block62;
{
std::string v120;
v120 = gea_body_fn_decl_f3_1123((gea_arg_0->effectiveBpm));
gea::detail::assignString(v11, (gea::concatStrings({("HOST LOCKED ("), v120, (" BPM) | DISABLE SYNC TO EDIT")})));
goto block63;
}
block62:
{
std::string v123;
v123 = gea_body_fn_decl_f3_1123((gea_arg_0->internalBpm));
gea::detail::assignString(v11, (gea::concatStrings({("INTERNAL "), v123, (" BPM | DRAG/WHEEL | DBL-CLK: 120")})));
}
block63:
return v11;
}
block60:
if (!((b4) == (13))) goto block66;
{
std::string v12;
if (!((gea_arg_0->syncEnabled) != (0))) goto block68;
gea::detail::assignString(v12, ("TAP TEMPO: DISABLE SYNC FOR INTERNAL CLOCK"));
goto block69;
block68:
gea::detail::assignString(v12, ("CLICK REPEATEDLY TO TAP INTERNAL TEMPO"));
block69:
return v12;
}
block66:
if (!((b4) == (3))) goto block72;
return ("CLICK TO BROWSE ALL 16 FACTORY PRESETS");
block72:
if (!((b4) == (4))) goto block75;
return ("REVERT EDITS BACK TO SELECTED FACTORY PRESET");
block75:
if ((b4) == (5)) goto block79;
{
bool v13;
v13 = ((b4) == (6));
if (v13) goto block79;
if (!((b4) == (25))) goto block84;
return ("PATTERN TOOLS: CLEAR, FILL, SHIFT, COPY, EUCLID");
block84:
{
std::string v14;
if (!((gea_arg_0->selectedBank) == (0))) goto block86;
gea::detail::assignString(v14, ("BANK A"));
goto block87;
block86:
gea::detail::assignString(v14, ("BANK B"));
block87:
{
std::string v15;
std::string b12;
gea::detail::assignString(b12, std::move(v14));
if (!((gea_arg_0->hostSyncActive) != (0))) goto block89;
gea::detail::assignString(v15, ("HOST SYNC"));
goto block90;
block89:
gea::detail::assignString(v15, ("INT CLOCK"));
block90:
{
std::string b13;
double v143;
std::string v145;
double v146;
std::string v147;
gea::detail::assignString(b13, std::move(v15));
v143 = gea_arg_0->activeLength;
v145 = gea_body_fn_decl_f3_689((gea_arg_0->divisionIndex));
v146 = gea_body_fn_decl_f3_1784(gea_arg_0);
v147 = gea_body_fn_decl_f3_1123(v146);
return (gea::concatStrings({b12, ("  |  "), gea::host::detail::NumberText(static_cast<double>(v143)), (" STEPS  |  "), v145, (" @ "), v147, (" BPM  |  "), b13}));
}
}
}
}
block79:
return ("SELECT EDITING BANK (PRESERVES CHAIN SEQUENCE)");
}
}
}
std::string gea_body_fn_decl_f0_672(const gea::Ref<gea_class_decl_f0_669>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0) {
return gea_body_fn_decl_f0_672_stable_borrow(gea_this, gea_arg_0);
}
void gea_body_fn_decl_f0_1240_stable_borrow(const gea::Ref<gea_class_decl_f0_669>& , const gea::Ref<gea_class_decl_f11_115>& gea_arg_0, long long gea_arg_1, long long gea_arg_2) {
long long b0;
long long b1;
b0 = gea_arg_1;
b1 = gea_arg_2;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_0, (b0), (b1), (32), (32), (5), (623389439));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_0, (b0), (b1), (32), (32), (5), (1), (909786623));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_0, ((b0) + (5)), ((b1) + (7)), (10), (4), (2), (4083819007));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_0, ((b0) + (17)), ((b1) + (7)), (10), (4), (2), (4083819007));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_0, ((b0) + (7)), ((b1) + (16)), (2.2), (4059031807));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_0, ((b0) + (12)), ((b1) + (14)), (10), (4), (2), (4287249919));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_0, ((b0) + (25)), ((b1) + (16)), (2.2), (4059031807));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_0, ((b0) + (8)), ((b1) + (24)), (2.1), (2762384895));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_0, ((b0) + (16)), ((b1) + (24)), (2.1), (2762384895));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_0, ((b0) + (24)), ((b1) + (24)), (2.1), (4083819007));
return;
}
void gea_body_fn_decl_f0_1240(const gea::Ref<gea_class_decl_f0_669>& gea_this, gea::Ref<gea_class_decl_f11_115> gea_arg_0, long long gea_arg_1, long long gea_arg_2) {
return gea_body_fn_decl_f0_1240_stable_borrow(gea_this, gea_arg_0, std::move(gea_arg_1), std::move(gea_arg_2));
}
void gea_body_fn_decl_f0_1404_stable_borrow(const gea::Ref<gea_class_decl_f0_669>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, const gea::Ref<gea_class_decl_f11_115>& gea_arg_1) {
double v14;
v14 = gea_arg_0->openOverlay;
if (!(v14 == (0))) goto block3;
return;
block3:
{
long long v0;
if (!(v14 == (1))) goto block6;
{
long long b7;
long long v19;
long long v20;
long long v21;
long long v22;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (static_cast<long long>((286)) + (3)), (static_cast<long long>((54)) + (4)), (336), (256), (8), (269620309));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (286), (54), (336), (256), (8), (623389439));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_1, (286), (54), (336), (256), (8), (1.2), (909786623));
b7 = (0);
v19 = static_cast<long long>((286)) + (8);
v20 = static_cast<long long>((160)) + (4);
v21 = static_cast<long long>((54)) + (8);
v22 = static_cast<long long>((28)) + (2);
block7:
if (!(((b7)) < 16LL)) goto block11;
if (!(((b7)) < 8LL)) goto block13;
v0 = (0);
goto block14;
block13:
v0 = (1);
block14:
{
long long v1;
long long b9;
long long b10;
long long b11;
long long b12;
bool b13;
bool b14;
b9 = v0;
b10 = (gea::integerRemainder((b7), (8)));
b11 = (v19 + ((b9) * v20));
b12 = (v21 + ((b10) * v22));
b13 = ((gea_arg_0->presetIndex) == (b7));
b14 = ((gea_arg_0->hoverTarget) == ((500) + (b7)));
if (!(b13)) goto block16;
v1 = (4083819007);
goto block17;
block16:
{
long long v2;
if (!(b14)) goto block19;
v2 = (791885567);
goto block20;
block19:
v2 = (438116351);
block20:
v1 = v2;
}
block17:
{
long long b8;
b8 = v1;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (b11), (b12), (160), (28), (4), (b8));
if (!(b14)) goto block26;
{
bool v3;
v3 = (!(b13));
if (!(v3)) goto block26;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_1, (b11), (b12), (160), (28), (4), (1), (4083819007));
}
block26:
{
long long v4;
std::string v53;
long long v55;
long long v57;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v53 = gea_body_fn_decl_f3_1001((b7));
v55 = (b11) + (8);
v57 = (b12) + (17);
if (!(b13)) goto block28;
v4 = (4059031807);
goto block29;
block28:
{
long long v5;
if (!(b14)) goto block31;
v5 = (4059031807);
goto block32;
block31:
v5 = (2762384895);
block32:
v4 = v5;
}
block29:
{
long long v6;
if (!(b13)) goto block34;
v6 = (1);
goto block35;
block34:
v6 = (0);
block35:
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, std::move(v53), v55, v57, (9.5), v4, (gea::Optional<double>{(0)}), (gea::Optional<double>{v6}));
b7 = ((b7) + 1);
goto block7;
}
}
}
}
block11:
return;
}
block6:
if (!(v14 == (3))) goto block38;
{
std::string v7;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (static_cast<long long>((720)) + (3)), (static_cast<long long>((412)) + (4)), (332), (152), (8), (269620309));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (720), (412), (332), (152), (8), (623389439));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_1, (720), (412), (332), (152), (8), (1.2), (909786623));
if (!((gea_arg_0->selectedBank) == (0))) goto block40;
gea::detail::assignString(v7, ("BANK A"));
goto block41;
block40:
gea::detail::assignString(v7, ("BANK B"));
block41:
{
std::string b15;
long long b16;
long long b17;
long long b18;
long long b1;
long long v75;
long long v76;
long long v77;
long long v78;
long long v79;
long long v80;
long long v81;
long long v82;
long long v83;
long long v84;
gea::detail::assignString(b15, std::move(v7));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, static_cast<std::string>((gea::concatStrings({("PATTERN TOOLS  ("), b15, (")")}))), (static_cast<long long>((720)) + (12)), (static_cast<long long>((412)) + (17)), (9), (2762384895), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
b16 = (3);
b17 = (100);
b18 = (26);
b1 = (0);
v75 = b16;
v76 = b16;
v77 = static_cast<long long>((720)) + (10);
v78 = b17;
v79 = v78 + (6);
v80 = static_cast<long long>((412)) + (26);
v81 = b18;
v82 = v81 + (5);
v83 = b17;
v84 = b18;
block42:
if (!(((b1)) < 12LL)) goto block46;
{
long long b2;
double b3;
long long b4;
double b5;
bool b6;
long long v102;
double v103;
std::string v105;
b2 = (gea::integerRemainder((b1), v75));
b3 = (gea::host::Math::detail::floor_invoke(nullptr, static_cast<double>((static_cast<double>((b1)) / static_cast<double>(v76)))));
b4 = (v77 + ((b2) * v79));
b5 = (v80 + (gea::float64Product((b3) * v82)));
b6 = ((gea_arg_0->hoverTarget) == ((530) + (b1)));
v102 = b4;
v103 = b5;
v105 = gea_body_fn_decl_f4_93((b1));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, v102, v103, v83, v84, std::move(v105), (false), (b6), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(true)}), (gea::Optional<double>{(0)}));
b1 = ((b1) + 1);
goto block42;
}
block46:
return;
}
}
block38:
if (!(v14 == (2))) goto block52;
{
bool v8;
double v115;
v115 = gea_arg_0->popoverStepIndex;
v8 = (v115 >= (0));
if (!(v8)) goto block52;
{
std::string v9;
double b19;
double v117;
long long v118;
double b20;
double b21;
long long b22;
long long v134;
bool b23;
long long v137;
bool b24;
long long v140;
bool b25;
double b26;
double b27;
long long b28;
double v168;
long long v170;
b19 = v115;
v117 = b19;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v118 = gea_body_fn_decl_f3_3921(gea_arg_0);
b20 = (gea_body_fn_decl_f7_40((v117 - v118), (0), (static_cast<long long>((16)) - (1))));
b21 = (gea_body_fn_decl_f19_1847((b20)));
b22 = (gea_body_fn_decl_f19_1926());
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, ((b21) + (3)), ((b22) + (4)), (252), (188), (8), (269620309));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (b21), (b22), (252), (188), (8), (623389439));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_1, (b21), (b22), (252), (188), (8), (1.4), (4083819007));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v134 = gea_body_fn_decl_f3_4444(gea_arg_0, (b19));
b23 = ((v134) != 0LL);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v137 = gea_body_fn_decl_f3_4601(gea_arg_0, (b19));
b24 = ((v137) != 0LL);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v140 = gea_body_fn_decl_f3_4517(gea_arg_0, (b19));
b25 = ((v140) != 0LL);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b26 = (gea_body_fn_decl_f3_4559(gea_arg_0, (b19)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b27 = (gea_body_fn_decl_f3_4580(gea_arg_0, (b19)));
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b28 = (gea_body_fn_decl_f3_4538(gea_arg_0, (b19)));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, static_cast<std::string>((gea::concatStrings({("STEP "), gea::host::detail::NumberText(static_cast<double>(((b19) + (1)))), (" INSPECTOR")}))), ((b21) + (12)), ((b22) + (20)), (10), (4059031807), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (((b21) + (252)) - (26)), ((b22) + (6)), (20), (20), ("X"), (false), (false), (false), (gea::Optional<double>{(3596043775)}), (gea::Optional<double>{(9)}), (gea::Optional<double>{(3)}), (gea::Optional<bool>{(true)}), (gea::Optional<double>{(0)}));
v168 = (b21) + (10);
v170 = (b22) + (34);
if (!(b23)) goto block54;
gea::detail::assignString(v9, ("ACTIVE"));
goto block55;
block54:
gea::detail::assignString(v9, ("MUTED"));
block55:
{
double v10;
double b29;
long long b30;
double b31;
double v225;
double b32;
long long b33;
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, v168, v170, (72), (24), std::move(v9), (b23), (false), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(true)}), (gea::Optional<double>{(0)}));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, ((b21) + (88)), ((b22) + (34)), (76), (24), ("STACCATO"), (b24), (false), (false), (gea::Optional<double>{(3596043775)}), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(true)}), (gea::Optional<double>{(0)}));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, ((b21) + (170)), ((b22) + (34)), (72), (24), ("TIE NEXT"), (b25), (false), (false), (gea::Optional<double>{(4071441151)}), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(true)}), (gea::Optional<double>{(0)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("LEVEL"), ((b21) + (12)), ((b22) + (89)), (9), (2762384895), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
b29 = ((b21) + (68));
b30 = (static_cast<long long>((252)) - (114));
b31 = (gea_body_fn_decl_f7_40((((b26) - (0.1)) / (0.9)), (0), (1)));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_853(gea_arg_1, (b29), ((b22) + (80)), (b30), (10), (b31), (4), (438116351), (4083819007));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_1, ((b29) + (gea::float64Product((b31) * (b30)))), ((b22) + (85)), (6), (4059031807));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v225 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b26) * (100)))));
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, static_cast<std::string>((gea::concatStrings({gea::host::detail::NumberText(static_cast<double>(v225)), ("%")}))), (((b21) + (252)) - (10)), ((b22) + (89)), (9), (4059031807), (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("GATE"), ((b21) + (12)), ((b22) + (126)), (9), (2762384895), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
b32 = ((b21) + (68));
b33 = (static_cast<long long>((252)) - (134));
if (!((b27) < (0))) goto block57;
{
double v245;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v245 = gea_body_fn_decl_f3_1883(gea_arg_0);
v10 = v245;
goto block58;
}
block57:
v10 = (b27);
block58:
{
long long v11;
double b34;
double b35;
double v251;
long long v253;
long long v254;
double v255;
b34 = v10;
b35 = (gea_body_fn_decl_f7_40((((b34) - (0.05)) / (0.95)), (0), (1)));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v251 = b32;
v253 = (b22) + (118);
v254 = b33;
v255 = b35;
if (!((b27) < (0))) goto block60;
v11 = (2762384895);
goto block61;
block60:
v11 = (4071441151);
block61:
{
long long v12;
double v262;
long long v264;
gea_body_fn_decl_f11_853(gea_arg_1, v251, v253, v254, (10), v255, (4), (438116351), v11);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v262 = (b32) + (gea::float64Product((b35) * (b33)));
v264 = (b22) + (123);
if (!((b27) < (0))) goto block63;
v12 = (2762384895);
goto block64;
block63:
v12 = (4071441151);
block64:
{
std::string v13;
double v269;
long long v271;
gea_body_fn_decl_f11_699(gea_arg_1, v262, v264, (5.5), v12);
v269 = ((b21) + (252)) - (56);
v271 = (b22) + (112);
if (!((b27) < (0))) goto block66;
gea::detail::assignString(v13, ("GLOB"));
goto block67;
block66:
{
double v276;
v276 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b27) * (100)))));
gea::detail::assignString(v13, (gea::concatStrings({gea::host::detail::NumberText(static_cast<double>(v276)), ("%")})));
}
block67:
{
double b36;
long long b37;
long long b0;
double v300;
long long v301;
long long v302;
long long v303;
long long v304;
long long v305;
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, v269, v271, (46), (22), std::move(v13), ((b27) >= (0)), (false), (false), (gea::Optional<double>{(4071441151)}), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(true)}), (gea::Optional<double>{(0)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("RATCHET"), ((b21) + (12)), ((b22) + (168)), (9), (2762384895), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
b36 = ((b21) + (74));
b37 = (42);
gea_body_fn_decl_f13_37_stable_borrow(gea_arg_1, (b36), ((b22) + (152)), ((b37) * (4)), (24), (gea::Optional<bool>{(true)}), (gea::Optional<double>{(4)}));
b0 = (0);
v300 = b36;
v301 = b37;
v302 = b22;
v303 = v302 + (152);
v304 = b37;
v305 = b28;
block68:
if (!(((b0)) < 4LL)) goto block72;
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, (v300 + ((b0) * v301)), v303, v304, (24), static_cast<std::string>((gea::concatStrings({gea::host::detail::NumberText(static_cast<long long>(((b0) + (1)))), ("x")}))), (v305 == ((b0) + (1))), (false), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(9.5)}), (gea::Optional<bool>{(true)}));
b0 = ((b0) + 1);
goto block68;
block72:
return;
}
}
}
}
}
}
}
block52:
if (!(v14 == (4))) goto block75;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_539(gea_arg_1, (0), (0), (1080), (620), (303306393));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (320), (166), (440), (276), (8), (4075874815));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_1, (320), (166), (440), (276), (8), (1.4), (2980880639));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f0_1240_stable_borrow(gea_this, gea_arg_1, (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (18)));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("MORSE"), (static_cast<long long>((320)) + (62)), (static_cast<long long>((166)) + (34)), (16), (623323647), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("RHYTHMIC AMPLITUDE SEQUENCER  |  v0.3.0"), (static_cast<long long>((320)) + (62)), (static_cast<long long>((166)) + (48)), (9), (1549755391), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, ((static_cast<long long>((320)) + (440)) - (30)), (static_cast<long long>((166)) + (10)), (22), (22), ("X"), (false), (false), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v343 = (static_cast<long long>((166)) + (62));
gea_body_fn_decl_f11_813(gea_arg_1, (static_cast<long long>((320)) + (20)), v343, ((static_cast<long long>((320)) + (440)) - (20)), v343, (1), (3402021887));
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("PERFORMANCE & SEQUENCER SHORTCUTS"), (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (82)), (9.5), (4083819007), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v353 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("CLICK PAD             TOGGLE STEP ON / OFF"), (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (102)), (9), (623323647), v353, v353);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v357 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("HORIZONTAL DRAG       PAINT / ERASE MULTIPLE STEPS"), (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (118)), (9), (623323647), v357, v357);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v361 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("VERTICAL DRAG         ADJUST STEP AMPLITUDE LEVEL"), (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (134)), (9), (623323647), v361, v361);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v365 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("SHIFT + CLICK         TOGGLE STEP ACCENT (100%)"), (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (150)), (9), (623323647), v365, v365);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v369 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("ALT + CLICK           TOGGLE STEP STACCATO GATE"), (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (166)), (9), (623323647), v369, v369);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v373 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("RIGHT-CLICK PAD       OPEN STEP INSPECTOR POPOVER"), (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (182)), (9), (623323647), v373, v373);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v377 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("CLICK GAP BRIDGE      TIE / UNTIE ADJACENT OR WRAP STEPS"), (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (198)), (9), (623323647), v377, v377);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v381 = (gea::Optional<double>{(0)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("SHIFT+DRAG / DBL-CLK  4x FINE PRECISION / RESET KNOB"), (static_cast<long long>((320)) + (20)), (static_cast<long long>((166)) + (214)), (9), (623323647), v381, v381);
}
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, ((static_cast<long long>((320)) + (440)) - (86)), ((static_cast<long long>((166)) + (276)) - (38)), (72), (26), ("CLOSE"), (true), (false), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(9.5)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
block75:
return;
}
}
void gea_body_fn_decl_f0_1404(const gea::Ref<gea_class_decl_f0_669>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, gea::Ref<gea_class_decl_f11_115> gea_arg_1) {
return gea_body_fn_decl_f0_1404_stable_borrow(gea_this, gea_arg_0, gea_arg_1);
}
void gea_body_fn_decl_f0_2840_stable_borrow(const gea::Ref<gea_class_decl_f0_669>& gea_this, const gea::Ref<gea_class_decl_f3_1320>& gea_arg_0, const gea::Ref<gea_class_decl_f11_115>& gea_arg_1) {
bool v0;
bool b40;
bool v82;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3735(gea_arg_0);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_273(gea_arg_1);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_508(gea_arg_1, (3907378431), (1080), (620));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_539(gea_arg_1, (0), (0), (1080), (64), (4075874815));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_813(gea_arg_1, (0), (64), (1080), (64), (1), (3402021887));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f0_1240_stable_borrow(gea_this, gea_arg_1, (16), (16));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("MORSE"), (58), (32), (18), (623323647), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("RHYTHMIC AMPLITUDE SEQUENCER"), (58), (46), (8.5), (1549755391), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (286), (16), (28), (32), ("<"), (false), ((gea_arg_0->hoverTarget) == (1)), ((gea_arg_0->pressedTarget) == (1)), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
b40 = ((gea_arg_0->openOverlay) == (1));
v82 = (gea_arg_0->hoverTarget) == (3);
if (!(v82)) goto block2;
v0 = v82;
goto block3;
block2:
v0 = (b40);
block3:
{
double v1;
bool b41;
b41 = v0;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (318), (16), (236), (32), (4), (438116351));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b41)) goto block5;
v1 = (1.3);
goto block6;
block5:
v1 = (1);
block6:
{
long long v2;
if (!(b41)) goto block8;
v2 = (4083819007);
goto block9;
block8:
v2 = (909786623);
block9:
{
std::string v3;
gea_body_fn_decl_f11_656(gea_arg_1, (318), (16), (236), (32), (4), v1, v2);
if (!((gea_arg_0->presetModified) != (0))) goto block11;
{
std::string v89;
v89 = gea_body_fn_decl_f3_1001((gea_arg_0->presetIndex));
gea::detail::assignString(v3, (gea::appendedStrings(std::move(v89), {(" *")})));
goto block12;
}
block11:
{
std::string v92;
v92 = gea_body_fn_decl_f3_1001((gea_arg_0->presetIndex));
gea::detail::assignString(v3, std::move(v92));
}
block12:
{
long long v4;
std::string b42;
long long v93;
long long v94;
gea::detail::assignString(b42, std::move(v3));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v93 = static_cast<long long>((318)) + (12);
v94 = static_cast<long long>((16)) + (20);
if (!((gea_arg_0->presetModified) != (0))) goto block14;
v4 = (4071441151);
goto block15;
block14:
v4 = (4059031807);
block15:
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, b42, v93, v94, (10), v4, (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v102 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("v"), ((static_cast<long long>((318)) + (236)) - (12)), (static_cast<long long>((16)) + (20)), (9), (2762384895), v102, v102);
}
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (558), (16), (28), (32), (">"), (false), ((gea_arg_0->hoverTarget) == (2)), ((gea_arg_0->pressedTarget) == (2)), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
if (!((gea_arg_0->presetModified) != (0))) goto block17;
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (590), (16), (42), (32), ("REV"), (false), ((gea_arg_0->hoverTarget) == (4)), (false), (gea::Optional<double>{(4071441151)}), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
goto block18;
block17:
gea_body_fn_decl_f15_282_stable_borrow(gea_arg_1, (590), (16), (42), (32), ("REV"), (false), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}));
block18:
{
bool v5;
double v126;
bool b43;
bool b44;
double v129;
bool v130;
gea_body_fn_decl_f13_37_stable_borrow(gea_arg_1, (648), (16), (144), (32), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(4)}));
v126 = gea_arg_0->selectedBank;
b43 = (v126 == (0));
b44 = (v126 == (1));
v129 = gea_arg_0->pendingBank;
v130 = v129 == (0);
if (!(v130)) goto block20;
v5 = ((gea_arg_0->playingBank) != (0));
goto block21;
block20:
v5 = v130;
block21:
{
bool v6;
bool b45;
bool v133;
b45 = v5;
v133 = v129 == (1);
if (!(v133)) goto block23;
v6 = ((gea_arg_0->playingBank) != (1));
goto block24;
block23:
v6 = v133;
block24:
{
bool b46;
b46 = v6;
{ auto&& v139 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, (648), (16), (72), (32), ("BANK A"), (b43), ((gea_arg_0->hoverTarget) == (5)), v139, (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(9.5)}), v139);
}
if (!((gea_arg_0->playingBank) == (0))) goto block26;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_1, (static_cast<long long>((648)) + (10)), (static_cast<long long>((16)) + (9)), (2.8), (1923642879));
goto block27;
block26:
if (!(b45)) goto block27;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_733(gea_arg_1, (static_cast<long long>((648)) + (10)), (static_cast<long long>((16)) + (9)), (2.8), (1.4), (4071441151));
block27:
{ auto&& v153 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, (720), (16), (72), (32), ("BANK B"), (b44), ((gea_arg_0->hoverTarget) == (6)), v153, (gea::Optional<double>{(4071441151)}), (gea::Optional<double>{(9.5)}), v153);
}
if (!((gea_arg_0->playingBank) == (1))) goto block32;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_1, (static_cast<long long>((720)) + (10)), (static_cast<long long>((16)) + (9)), (2.8), (1923642879));
goto block33;
block32:
if (!(b46)) goto block33;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_733(gea_arg_1, (static_cast<long long>((720)) + (10)), (static_cast<long long>((16)) + (9)), (2.8), (1.4), (4083819007));
block33:
{
bool v164;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v164 = gea_body_fn_decl_f3_2758(gea_arg_0);
if (!(v164)) goto block38;
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (808), (16), (44), (32), ("UNDO"), (false), ((gea_arg_0->hoverTarget) == (7)), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
goto block39;
block38:
gea_body_fn_decl_f15_282_stable_borrow(gea_arg_1, (808), (16), (44), (32), ("UNDO"), (false), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}));
block39:
{
bool v174;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v174 = gea_body_fn_decl_f3_2770(gea_arg_0);
if (!(v174)) goto block41;
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (856), (16), (44), (32), ("REDO"), (false), ((gea_arg_0->hoverTarget) == (8)), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
goto block42;
block41:
gea_body_fn_decl_f15_282_stable_borrow(gea_arg_1, (856), (16), (44), (32), ("REDO"), (false), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}));
block42:
{
std::string v7;
bool b47;
b47 = ((gea_arg_0->bypass) != (0));
if (!(b47)) goto block44;
gea::detail::assignString(v7, ("BYPASS"));
goto block45;
block44:
gea::detail::assignString(v7, ("ACTIVE"));
block45:
{
long long v8;
bool v187;
bool v189;
bool v191;
v187 = b47;
v189 = (gea_arg_0->hoverTarget) == (9);
v191 = (gea_arg_0->pressedTarget) == (9);
if (!(b47)) goto block47;
v8 = (3596043775);
goto block48;
block47:
v8 = (1923642879);
block48:
{
long long v9;
if (!(b47)) goto block50;
v9 = (4059031807);
goto block51;
block50:
v9 = (1923642879);
block51:
{
long long v10;
bool b48;
long long v215;
double v216;
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (910), (16), (96), (32), std::move(v7), v187, v189, v191, (gea::Optional<double>{v8}), (gea::Optional<double>{(9.5)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{v9}));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (1014), (16), (50), (32), ("INFO"), ((gea_arg_0->openOverlay) == (4)), ((gea_arg_0->hoverTarget) == (10)), (false), (gea::Optional<double>{(623389439)}), (gea::Optional<double>{(9)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
gea_body_fn_decl_f17_47_stable_borrow(gea_arg_1, (16), (74), (254), (184), (7), (4075874815), (3402021887));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("CLOCK & SYNC"), (static_cast<long long>((16)) + (12)), (static_cast<long long>((74)) + (18)), (9.5), (1549755391), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
b48 = ((gea_arg_0->isPlaying) != (0));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v215 = (static_cast<long long>((16)) + (254)) - (44);
v216 = (74) + (14.5);
if (!(b48)) goto block53;
v10 = (1923642879);
goto block54;
block53:
v10 = (2980880639);
block54:
{
std::string v11;
gea_body_fn_decl_f11_699(gea_arg_1, v215, v216, (3), v10);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(b48)) goto block56;
gea::detail::assignString(v11, ("RUN"));
goto block57;
block56:
gea::detail::assignString(v11, ("IDLE"));
block57:
{
long long v12;
long long v220;
long long v221;
v220 = (static_cast<long long>((16)) + (254)) - (12);
v221 = static_cast<long long>((74)) + (18);
if (!(b48)) goto block59;
v12 = (1923642879);
goto block60;
block59:
v12 = (2088731391);
block60:
{
std::string v13;
bool b49;
bool b50;
double v229;
std::string v230;
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, std::move(v11), v220, v221, (8.5), v12, (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
b49 = ((gea_arg_0->syncEnabled) != (0));
b50 = ((gea_arg_0->hostSyncActive) != (0));
v229 = gea_body_fn_decl_f3_1784(gea_arg_0);
v230 = gea_body_fn_decl_f3_1123(v229);
if (!(b50)) goto block62;
gea::detail::assignString(v13, ("HOST LOCKED"));
goto block63;
block62:
gea::detail::assignString(v13, ("INTERNAL BPM"));
block63:
{
long long v14;
if (!(b50)) goto block65;
v14 = (1923642879);
goto block66;
block65:
v14 = (4287249919);
block66:
{
bool v15;
bool v234;
v234 = (gea_arg_0->hoverTarget) == (12);
if (!(v234)) goto block68;
v15 = v234;
goto block69;
block68:
v15 = ((gea_arg_0->activeDragKnob) == (100));
block69:
{
std::string v16;
gea_body_fn_decl_f9_27_stable_borrow(gea_arg_1, (28), (104), (136), (44), std::move(v230), std::move(v13), (gea::Optional<double>{v14}), (gea::Optional<bool>{v15}), (gea::Optional<bool>{(b50)}), (gea::Optional<double>{(18)}));
if (!(b50)) goto block71;
gea::detail::assignString(v16, ("DAW LOCK"));
goto block72;
block71:
{
std::string v17;
if (!(b49)) goto block74;
gea::detail::assignString(v17, ("SYNC ON"));
goto block75;
block74:
gea::detail::assignString(v17, ("INT CLK"));
block75:
gea::detail::assignString(v16, std::move(v17));
}
block72:
{
long long v18;
bool v244;
bool v246;
v244 = b49;
v246 = (gea_arg_0->hoverTarget) == (11);
if (!(b50)) goto block77;
v18 = (1923642879);
goto block78;
block77:
v18 = (4083819007);
block78:
{
long long v19;
if (!(b50)) goto block80;
v19 = (4059031807);
goto block81;
block80:
v19 = (0);
block81:
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (172), (104), (86), (20), std::move(v16), v244, v246, (false), (gea::Optional<double>{v18}), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{v19}));
if (!(b49)) goto block83;
gea_body_fn_decl_f15_282_stable_borrow(gea_arg_1, (172), (128), (86), (20), ("TAP TEMPO"), (false), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}));
goto block84;
block83:
{
double v257;
v257 = gea_arg_0->pressedTarget;
{ auto&& v258 = (v257 == (13));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (172), (128), (86), (20), ("TAP TEMPO"), v258, ((gea_arg_0->hoverTarget) == (13)), v258, (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
}
}
block84:
{
std::string v275;
double v289;
double v290;
double v292;
double b51;
double v295;
std::string v300;
long long v311;
long long v312;
double v313;
std::string v314;
long long v322;
long long v323;
double v324;
std::string v325;
long long v333;
long long v334;
double v335;
std::string v336;
long long v348;
long long v349;
double v350;
std::string v351;
long long v359;
long long v360;
double v361;
std::string v362;
long long v370;
long long v371;
double v372;
std::string v373;
long long b4;
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (28), (162), (28), (42), ("<"), (false), ((gea_arg_0->hoverTarget) == (14)), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
v275 = gea_body_fn_decl_f3_689((gea_arg_0->divisionIndex));
gea_body_fn_decl_f9_27_stable_borrow(gea_arg_1, (60), (162), (166), (42), std::move(v275), ("DIVISION"), (gea::Optional<double>{(4059031807)}), (gea::Optional<bool>{((gea_arg_0->hoverTarget) == (15))}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(16)}));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (230), (162), (28), (42), (">"), (false), ((gea_arg_0->hoverTarget) == (16)), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
v289 = gea_arg_0->activeLength;
v290 = gea_body_fn_decl_f3_1784(gea_arg_0);
v292 = gea_body_fn_decl_f2_193((0), v289, v290, (gea_arg_0->divisionIndex), (0.5));
b51 = (gea::float64Product(v292 * (1000)));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v295 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((b51)));
v300 = gea_body_fn_decl_f3_1123((gea::float64Product((gea::float64Product((b51) * (gea_arg_0->activeLength))) * (0.001))));
{ auto&& v305 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, static_cast<std::string>((gea::concatStrings({("STEP "), gea::host::detail::NumberText(static_cast<double>(v295)), (" ms  |  CYCLE "), v300, (" s")}))), ((16) + (gea::float64Product((254) * (0.5)))), (static_cast<long long>((74)) + (158)), (8.5), (1549755391), v305, v305);
}
gea_body_fn_decl_f17_47_stable_borrow(gea_arg_1, (280), (74), (258), (184), (7), (4075874815), (3402021887));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("AMPLITUDE"), (static_cast<long long>((280)) + (12)), (static_cast<long long>((74)) + (18)), (9.5), (1549755391), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
v311 = gea_body_fn_decl_f19_1656((0));
v312 = gea_body_fn_decl_f19_1708((0));
v313 = gea_arg_0->depth;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v314 = gea_body_fn_decl_f3_5174(gea_arg_0, (0));
{ auto&& v320 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f12_59_stable_borrow(gea_arg_1, v311, v312, (25), v313, ("DEPTH"), std::move(v314), (true), ((gea_arg_0->hoverTarget) == (static_cast<long long>((100)) + (0))), ((gea_arg_0->activeDragKnob) == (0)), v320, v320);
}
v322 = gea_body_fn_decl_f19_1656((2));
v323 = gea_body_fn_decl_f19_1708((2));
v324 = gea_arg_0->mix;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v325 = gea_body_fn_decl_f3_5174(gea_arg_0, (2));
{ auto&& v331 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f12_59_stable_borrow(gea_arg_1, v322, v323, (25), v324, ("MIX"), std::move(v325), (true), ((gea_arg_0->hoverTarget) == (static_cast<long long>((100)) + (2))), ((gea_arg_0->activeDragKnob) == (2)), v331, v331);
}
v333 = gea_body_fn_decl_f19_1656((6));
v334 = gea_body_fn_decl_f19_1708((6));
v335 = gea_arg_0->outputNorm;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v336 = gea_body_fn_decl_f3_5174(gea_arg_0, (6));
gea_body_fn_decl_f12_59_stable_borrow(gea_arg_1, v333, v334, (17), v335, ("OUTPUT"), std::move(v336), (false), ((gea_arg_0->hoverTarget) == (static_cast<long long>((100)) + (6))), ((gea_arg_0->activeDragKnob) == (6)), (gea::Optional<bool>{(false)}), (gea::Optional<bool>{(true)}));
gea_body_fn_decl_f17_47_stable_borrow(gea_arg_1, (548), (74), (264), (184), (7), (4075874815), (3402021887));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("ENVELOPE"), (static_cast<long long>((548)) + (12)), (static_cast<long long>((74)) + (18)), (9.5), (1549755391), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
v348 = gea_body_fn_decl_f19_1656((1));
v349 = gea_body_fn_decl_f19_1708((1));
v350 = gea_arg_0->gate;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v351 = gea_body_fn_decl_f3_5174(gea_arg_0, (1));
{ auto&& v357 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f12_59_stable_borrow(gea_arg_1, v348, v349, (25), v350, ("GATE"), std::move(v351), (true), ((gea_arg_0->hoverTarget) == (static_cast<long long>((100)) + (1))), ((gea_arg_0->activeDragKnob) == (1)), v357, v357);
}
v359 = gea_body_fn_decl_f19_1656((4));
v360 = gea_body_fn_decl_f19_1708((4));
v361 = gea_arg_0->attackNorm;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v362 = gea_body_fn_decl_f3_5174(gea_arg_0, (4));
{ auto&& v368 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f12_59_stable_borrow(gea_arg_1, v359, v360, (17), v361, ("ATTACK"), std::move(v362), (false), ((gea_arg_0->hoverTarget) == (static_cast<long long>((100)) + (4))), ((gea_arg_0->activeDragKnob) == (4)), v368, v368);
}
v370 = gea_body_fn_decl_f19_1656((5));
v371 = gea_body_fn_decl_f19_1708((5));
v372 = gea_arg_0->releaseNorm;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v373 = gea_body_fn_decl_f3_5174(gea_arg_0, (5));
{ auto&& v379 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f12_59_stable_borrow(gea_arg_1, v370, v371, (17), v372, ("RELEASE"), std::move(v373), (false), ((gea_arg_0->hoverTarget) == (static_cast<long long>((100)) + (5))), ((gea_arg_0->activeDragKnob) == (5)), v379, v379);
}
gea_body_fn_decl_f13_37_stable_borrow(gea_arg_1, (560), (222), (240), (24), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(4)}));
b4 = (0);
block85:
if (!(((b4)) < 4LL)) goto block89;
{
long long v387;
std::string v389;
v387 = (560) + ((b4) * (60));
v389 = gea_body_fn_decl_f3_887((b4));
{ auto&& v397 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, v387, (222), (60), (24), std::move(v389), ((gea_arg_0->shapeId) == (b4)), ((gea_arg_0->hoverTarget) == ((40) + (b4))), v397, (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(9)}), v397);
}
b4 = ((b4) + 1);
goto block85;
}
block89:
{
long long v20;
long long v407;
long long v408;
double v409;
std::string v410;
bool b52;
double v446;
long long v447;
gea_body_fn_decl_f17_47_stable_borrow(gea_arg_1, (822), (74), (242), (184), (7), (4075874815), (3402021887));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("GROOVE & STEREO"), (static_cast<long long>((822)) + (12)), (static_cast<long long>((74)) + (18)), (9.5), (1549755391), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
v407 = gea_body_fn_decl_f19_1656((3));
v408 = gea_body_fn_decl_f19_1708((3));
v409 = gea_arg_0->swing;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v410 = gea_body_fn_decl_f3_5174(gea_arg_0, (3));
{ auto&& v416 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f12_59_stable_borrow(gea_arg_1, v407, v408, (25), v409, ("SWING"), std::move(v410), (true), ((gea_arg_0->hoverTarget) == (static_cast<long long>((100)) + (3))), ((gea_arg_0->activeDragKnob) == (3)), v416, v416);
}
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v421 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("STEPS"), ((968) + (gea::float64Product((50) * (0.5)))), (static_cast<long long>((120)) - (6)), (8.5), (1549755391), v421, v421);
}
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (934), (120), (30), (26), ("-"), (false), ((gea_arg_0->hoverTarget) == (17)), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
{ auto&& v433 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f9_27_stable_borrow(gea_arg_1, (968), (120), (50), (26), static_cast<std::string>((std::string(gea::host::detail::toString(static_cast<double>((gea_arg_0->activeLength)))))), (""), (gea::Optional<double>{(4059031807)}), v433, v433, (gea::Optional<double>{(13)}));
}
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (1022), (120), (30), (26), ("+"), (false), ((gea_arg_0->hoverTarget) == (18)), (false), (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
b52 = ((gea_arg_0->stereoMode) == (1));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v446 = (968) + (gea::float64Product((50) * (0.5)));
v447 = static_cast<long long>((174)) - (6);
if (!(b52)) goto block91;
v20 = (1549755391);
goto block92;
block91:
v20 = (2088731391);
block92:
{ auto&& v449 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("OFFSET"), v446, v447, (8.5), v20, v449, v449);
}
if (!(b52)) goto block94;
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (934), (174), (30), (26), ("-"), (false), ((gea_arg_0->hoverTarget) == (19)), (false), (gea::Optional<double>{(4071441151)}), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
gea_body_fn_decl_f9_27_stable_borrow(gea_arg_1, (968), (174), (50), (26), static_cast<std::string>((gea::concatStrings({("+"), gea::host::detail::NumberText(static_cast<double>((gea_arg_0->stereoOffset)))}))), (""), (gea::Optional<double>{(4071441151)}), (gea::Optional<bool>{(true)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(12)}));
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (1022), (174), (30), (26), ("+"), (false), ((gea_arg_0->hoverTarget) == (20)), (false), (gea::Optional<double>{(4071441151)}), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
goto block95;
block94:
gea_body_fn_decl_f15_282_stable_borrow(gea_arg_1, (934), (174), (30), (26), ("-"), (false), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}));
{ auto&& v475 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f9_27_stable_borrow(gea_arg_1, (968), (174), (50), (26), ("---"), (""), (gea::Optional<double>{(2762384895)}), v475, v475, (gea::Optional<double>{(11)}));
}
gea_body_fn_decl_f15_282_stable_borrow(gea_arg_1, (1022), (174), (30), (26), ("+"), (false), (gea::Optional<double>{(12)}), (gea::Optional<double>{(4)}));
block95:
{
long long b3;
gea_body_fn_decl_f13_37_stable_borrow(gea_arg_1, (834), (222), (218), (24), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(4)}));
b3 = (0);
block96:
if (!(((b3)) < 4LL)) goto block100;
{
double v486;
std::string v488;
v486 = (834) + (gea::float64Product((b3) * (54.5)));
v488 = gea_body_fn_decl_f3_963((b3));
{ auto&& v496 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, v486, (222), (54.5), (24), std::move(v488), ((gea_arg_0->stereoMode) == (b3)), ((gea_arg_0->hoverTarget) == ((50) + (b3))), v496, (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(8.5)}), v496);
}
b3 = ((b3) + 1);
goto block96;
}
block100:
{
std::string v21;
double v502;
bool b53;
v502 = gea_arg_0->stereoMode;
b53 = (v502 != (0));
if (!((gea_arg_0->selectedBank) == (0))) goto block102;
gea::detail::assignString(v21, ("BANK A"));
goto block103;
block102:
gea::detail::assignString(v21, ("BANK B"));
block103:
{
std::string v22;
std::string b54;
gea::detail::assignString(b54, std::move(v21));
if (!(b53)) goto block105;
{
std::string v507;
v507 = gea_body_fn_decl_f3_925(v502);
gea::detail::assignString(v22, (gea::concatStrings({("  |  "), v507, (" (L/R)")})));
goto block106;
}
block105:
gea::detail::assignString(v22, (""));
block106:
{
std::string v23;
std::string b55;
std::string v510;
double v513;
std::string b56;
gea::detail::assignString(b55, std::move(v22));
v510 = gea_body_fn_decl_f3_849((gea_arg_0->shapeId));
v513 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((gea_arg_0->depth) * (100)))));
gea::concatStringsInto(b56, b54, ("  |  "), v510, ("  |  DEPTH "), gea::host::detail::NumberText(static_cast<double>(v513)), ("%"), b55);
gea_body_fn_decl_f6_39_stable_borrow(gea_arg_1, (16), (268), (1048), (96), static_cast<gea::Ref<gea::TypedArray<double>>>((gea_arg_0->envelopeCache->curveL)), static_cast<gea::Ref<gea::TypedArray<double>>>((gea_arg_0->envelopeCache->curveR)), (256), (b53), static_cast<gea::Ref<gea::TypedArray<double>>>((gea_arg_0->envelopeCache->stepGridFractions)), (gea_arg_0->activeLength), (gea_arg_0->cycleProgress), (b48), ("RHYTHM ENVELOPE"), b56, (b47));
gea_body_fn_decl_f17_47_stable_borrow(gea_arg_1, (16), (374), (1048), (200), (7), (4075874815), (3402021887));
if (!((gea_arg_0->stereoMode) == (3))) goto block108;
{
std::string v24;
if (!((gea_arg_0->editingChannel) == (0))) goto block111;
gea::detail::assignString(v24, ("  [CH L]"));
goto block112;
block111:
gea::detail::assignString(v24, ("  [CH R]"));
block112:
gea::detail::assignString(v23, std::move(v24));
goto block109;
}
block108:
gea::detail::assignString(v23, (""));
block109:
{
long long v25;
std::string b57;
std::string v527;
long long v528;
long long v529;
gea::detail::assignString(b57, std::move(v23));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea::concatStringsInto(v527, ("STEP SEQUENCER  -  "), b54, b57);
v528 = static_cast<long long>((16)) + (14);
v529 = static_cast<long long>((374)) + (23);
if (!((gea_arg_0->selectedBank) == (0))) goto block114;
v25 = (4083819007);
goto block115;
block114:
v25 = (3410957055);
block115:
{
bool v26;
bool b58;
bool v547;
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, std::move(v527), v528, v529, (10), v25, (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
b58 = ((gea_arg_0->activeLength) > (16));
gea_body_fn_decl_f13_37_stable_borrow(gea_arg_1, (296), (382), (116), (24), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(4)}));
{ auto&& v542 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, (296), (382), (58), (24), ("1-16"), ((gea_arg_0->gridPage) == (0)), ((gea_arg_0->hoverTarget) == (21)), v542, (gea::Optional<double>{(623389439)}), (gea::Optional<double>{(9)}), v542);
}
v547 = (gea_arg_0->gridPage) == (1);
if (!(v547)) goto block117;
v26 = (b58);
goto block118;
block117:
v26 = v547;
block118:
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, (354), (382), (58), (24), ("17-32"), v26, ((gea_arg_0->hoverTarget) == (22)), (gea::Optional<bool>{(!(b58))}), (gea::Optional<double>{(623389439)}), (gea::Optional<double>{(9)}), (gea::Optional<bool>{(false)}));
if (!((gea_arg_0->stereoMode) == (3))) goto block121;
gea_body_fn_decl_f13_37_stable_borrow(gea_arg_1, (424), (382), (68), (24), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(4)}));
{ auto&& v565 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, (424), (382), (34), (24), ("L"), ((gea_arg_0->editingChannel) == (0)), ((gea_arg_0->hoverTarget) == (23)), v565, (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(9)}), v565);
}
{ auto&& v573 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, (458), (382), (34), (24), ("R"), ((gea_arg_0->editingChannel) == (1)), ((gea_arg_0->hoverTarget) == (24)), v573, (gea::Optional<double>{(4071441151)}), (gea::Optional<double>{(9)}), v573);
}
block121:
{
long long b5;
long long v586;
long long v587;
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (954), (382), (98), (24), ("PATTERN TOOLS"), ((gea_arg_0->openOverlay) == (3)), ((gea_arg_0->hoverTarget) == (25)), (false), (gea::Optional<double>{(623389439)}), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(0)}));
b5 = (0);
v586 = static_cast<long long>((414)) + (144);
v587 = v586 + (5);
block122:
if (!(((b5)) < 4LL)) goto block126;
{
long long v27;
double b6;
double v596;
double v598;
double v600;
b6 = (gea_body_fn_decl_f19_1778(((b5) * (4))));
v596 = gea_body_fn_decl_f19_1778((((b5) * (4)) + (3)));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v598 = b6;
v600 = (v596 + (54)) - (b6);
if (!(((gea::integerRemainder((b5), (2)))) == 0LL)) goto block128;
v27 = (2980880639);
goto block129;
block128:
v27 = (3402021887);
block129:
gea_body_fn_decl_f11_616(gea_arg_1, v598, v587, v600, (3), (1.5), v27);
b5 = ((b5) + 1);
goto block122;
}
block126:
{
long long b59;
double b60;
bool b61;
long long b62;
long long b8;
long long v612;
double v613;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b59 = (gea_body_fn_decl_f3_3921(gea_arg_0));
b60 = (gea_arg_0->activeLength);
b61 = ((gea_arg_0->playingBank) == (gea_arg_0->selectedBank));
b62 = (static_cast<long long>((116)) - (24));
b8 = (0);
v612 = b59;
v613 = b60;
block130:
if (!(((b8)) < 16LL)) goto block134;
{
bool v28;
long long b37;
double b38;
bool b39;
bool v622;
b37 = (v612 + (b8));
b38 = (gea_body_fn_decl_f19_1778((b8)));
b39 = ((b37) < v613);
v622 = b39;
if (!(v622)) goto block136;
v28 = (b61);
goto block137;
block136:
v28 = v622;
block137:
{
bool v29;
if (!(v28)) goto block139;
v29 = ((gea_arg_0->playheadStep) == (b37));
goto block140;
block139:
v29 = v28;
block140:
{
bool b36;
b36 = v29;
if (!(b39)) goto block141;
goto block143;
block131:
b8 = ((b8) + 1);
goto block130;
block141:
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (b38), (414), (54), (144), (5), (3671576319));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_1, (b38), (414), (54), (144), (5), (1), (3317806847));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, static_cast<std::string>((std::string(gea::host::detail::toString(static_cast<double>(((b37) + (1))))))), ((b38) + (gea::float64Product((54) * (0.5)))), (static_cast<long long>((414)) + (17)), (9), (2088731391), (gea::Optional<double>{(1)}), (gea::Optional<double>{(0)}));
goto block131;
block143:
{
bool v30;
long long v643;
bool b34;
double b35;
bool v647;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v643 = gea_body_fn_decl_f3_4444(gea_arg_0, (b37));
b34 = ((v643) != 0LL);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b35 = (gea_body_fn_decl_f3_4559(gea_arg_0, (b37)));
v647 = b34;
if (!(v647)) goto block145;
v30 = ((b35) >= (0.94));
goto block146;
block145:
v30 = v647;
block146:
{
long long v32;
bool b28;
long long v651;
bool b29;
long long v654;
bool b30;
long long b31;
double v658;
bool b32;
bool b33;
b28 = v30;
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v651 = gea_body_fn_decl_f3_4517(gea_arg_0, (b37));
b29 = ((v651) != 0LL);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
v654 = gea_body_fn_decl_f3_4601(gea_arg_0, (b37));
b30 = ((v654) != 0LL);
if (!(static_cast<bool>(gea_arg_0))) gea::host::throwGetPropertyOfNullish<void>();
b31 = (gea_body_fn_decl_f3_4538(gea_arg_0, (b37)));
v658 = gea_arg_0->hoverTarget;
b32 = (v658 == ((200) + (b8)));
b33 = (v658 == ((400) + (b8)));
if (!(b34)) goto block148;
{
long long v31;
if (!(b32)) goto block150;
v31 = (858202623);
goto block151;
block150:
v31 = (975444479);
block151:
v32 = v31;
goto block152;
}
block148:
{
long long v33;
if (!(b32)) goto block154;
v33 = (791885567);
goto block155;
block154:
v33 = (623389439);
block155:
v32 = v33;
}
block152:
{
long long v34;
long long b27;
b27 = v32;
if (!(b36)) goto block157;
v34 = (4287249919);
goto block158;
block157:
{
long long v35;
if (!(b32)) goto block160;
v35 = (4083819007);
goto block161;
block160:
{
long long v36;
if (!(b34)) goto block163;
v36 = (3410957055);
goto block164;
block163:
v36 = (909786623);
block164:
v35 = v36;
}
block161:
v34 = v35;
}
block158:
{
double v37;
long long b26;
double v673;
b26 = v34;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (b38), (414), (54), (144), (5), (b27));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v673 = b38;
if (!(b36)) goto block166;
v37 = (2.4);
goto block167;
block166:
v37 = (1);
block167:
gea_body_fn_decl_f11_656(gea_arg_1, v673, (414), (54), (144), (5), v37, (b26));
if (!(b36)) goto block170;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, ((b38) + (4)), (static_cast<long long>((414)) + (3)), (static_cast<long long>((54)) - (8)), (4), (2), (4287249919));
block170:
{
double v38;
bool b25;
std::string v686;
b25 = (((gea::integerRemainder((b37), (4)))) == 0LL);
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v686 = std::string(gea::host::detail::toString(static_cast<double>(((b37) + (1)))));
if (!(((b31)) > 1LL)) goto block172;
v38 = ((b38) + (14));
goto block173;
block172:
v38 = ((b38) + (gea::float64Product((54) * (0.5))));
block173:
{
long long v39;
long long v694;
v694 = static_cast<long long>((414)) + (18);
if (!(b36)) goto block175;
v39 = (4059031807);
goto block176;
block175:
{
long long v40;
if (!(b25)) goto block178;
v40 = (4059031807);
goto block179;
block178:
v40 = (2762384895);
block179:
v39 = v40;
}
block176:
{
long long v42;
if (b25) goto block183;
{
bool v41;
v41 = (b36);
if (v41) goto block183;
v42 = (0);
goto block185;
}
block183:
v42 = (1);
block185:
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, std::move(v686), v38, v694, (9.5), v39, (gea::Optional<double>{(1)}), (gea::Optional<double>{v42}));
if (!(((b31)) > 1LL)) goto block191;
{
bool v43;
v43 = (b34);
if (!(v43)) goto block191;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (((b38) + (54)) - (21)), (static_cast<long long>((414)) + (8)), (17), (13), (3), (4071441151));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v714 = (gea::Optional<double>{(1)});
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, static_cast<std::string>((gea::concatStrings({("x"), gea::host::detail::NumberText(static_cast<long long>((b31)))}))), (((b38) + (54)) - (12.5)), ((414) + (17.5)), (8), (623323647), v714, v714);
}
}
block191:
if (!(b34)) goto block193;
{
double v44;
double v718;
double b22;
double b23;
long long b24;
v718 = gea_body_fn_decl_f7_40((b35), (0.05), (1));
b22 = (gea::host::Math::maxDirect({static_cast<double>((10)), static_cast<double>((gea::float64Product(v718 * (b62))))}));
b23 = ((static_cast<long long>((414)) + (116)) - (b22));
b24 = (static_cast<long long>((54)) - (12));
if (!(b30)) goto block195;
v44 = (gea::float64Product((b24) * (0.52)));
goto block196;
block195:
v44 = (b24);
block196:
{
long long v45;
double b21;
b21 = v44;
if (!(b28)) goto block198;
v45 = (4287249919);
goto block199;
block198:
v45 = (4083819007);
block199:
{
long long b20;
b20 = v45;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, ((b38) + (6)), (b23), (b21), (b22), (3), (b20));
if (!(b28)) goto block202;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, ((b38) + (6)), (b23), (b21), (3.5), (1.5), (4059031807));
block202:
if (!(((b31)) > 1LL)) goto block205;
{
long long b1;
long long v744;
double v745;
double v746;
double v747;
long long v748;
double v749;
long long v750;
b1 = (1);
v744 = b31;
v745 = b38;
v746 = v745 + (6);
v747 = b21;
v748 = b31;
v749 = b23;
v750 = static_cast<long long>((414)) + (116);
block206:
if (!((b1) < v744)) goto block205;
{
double b2;
b2 = (v746 + ((gea::float64Product(v747 * (b1))) / v748));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_813(gea_arg_1, (b2), v749, (b2), v750, (2), (438116351));
b1 = ((b1) + 1);
goto block206;
}
}
block205:
if (!(b30)) goto block214;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_656(gea_arg_1, ((((b38) + (6)) + (b21)) + (2)), (b23), (((b24) - (b21)) - (2)), (b22), (2), (0.8), (909786623));
goto block214;
}
}
}
block193:
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, ((b38) + (14)), (static_cast<long long>((414)) + (68)), (static_cast<long long>((54)) - (28)), (3), (1.5), (909786623));
block214:
{
long long v46;
long long b19;
b19 = (static_cast<long long>((414)) + (120));
if (!(b30)) goto block216;
v46 = (991960575);
goto block217;
block216:
{
long long v47;
if (!(b33)) goto block219;
v47 = (791885567);
goto block220;
block219:
v47 = (438116351);
block220:
v46 = v47;
}
block217:
{
long long b18;
b18 = v46;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, ((b38) + (4)), (b19), (static_cast<long long>((54)) - (8)), (20), (3), (b18));
if (b30) goto block224;
{
bool v48;
v48 = (b33);
if (!(v48)) goto block226;
}
block224:
{
long long v49;
double v788;
long long v789;
long long v790;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v788 = (b38) + (4);
v789 = b19;
v790 = static_cast<long long>((54)) - (8);
if (!(b30)) goto block228;
v49 = (3596043775);
goto block229;
block228:
v49 = (4083819007);
block229:
gea_body_fn_decl_f11_656(gea_arg_1, v788, v789, v790, (20), (3), (0.9), v49);
}
block226:
{
std::string v50;
if (!(b30)) goto block231;
gea::detail::assignString(v50, ("STAC"));
goto block232;
block231:
{
std::string v51;
if (!(b28)) goto block234;
gea::detail::assignString(v51, ("ACC"));
goto block235;
block234:
{
std::string v52;
if (!(b34)) goto block237;
{
double v797;
v797 = gea::host::Math::detail::round_invoke(nullptr, static_cast<double>((gea::float64Product((b35) * (100)))));
gea::detail::assignString(v52, (std::string(gea::host::detail::toString(static_cast<double>(v797)))));
goto block238;
}
block237:
gea::detail::assignString(v52, ("---"));
block238:
gea::detail::assignString(v51, std::move(v52));
}
block235:
gea::detail::assignString(v50, std::move(v51));
}
block232:
{
long long v53;
std::string b17;
gea::detail::assignString(b17, std::move(v50));
if (!(b30)) goto block240;
v53 = (3596043775);
goto block241;
block240:
{
long long v54;
if (!(b28)) goto block243;
v54 = (4287249919);
goto block244;
block243:
{
long long v55;
if (!(b34)) goto block246;
v55 = (2762384895);
goto block247;
block246:
v55 = (909786623);
block247:
v54 = v55;
}
block244:
v53 = v54;
}
block241:
{
long long v57;
long long b16;
double v804;
long long v806;
long long v807;
b16 = v53;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
v804 = (b38) + (gea::float64Product((54) * (0.5)));
v806 = (b19) + (13);
v807 = b16;
if (b30) goto block251;
{
bool v56;
v56 = (b28);
if (v56) goto block251;
v57 = (0);
goto block253;
}
block251:
v57 = (1);
block253:
{
bool v58;
bool v814;
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, b17, v804, v806, (8), v807, (gea::Optional<double>{(1)}), (gea::Optional<double>{v57}));
v814 = (b8) < (static_cast<long long>((16)) - (1));
if (!(v814)) goto block255;
v58 = (((b37) + (1)) < (b60));
goto block256;
block255:
v58 = v814;
block256:
{
bool v59;
bool b15;
bool v821;
b15 = v58;
v821 = (b8) == (static_cast<long long>((16)) - (1));
if (!(v821)) goto block258;
v59 = (((b59)) == 0LL);
goto block259;
block258:
v59 = v821;
block259:
{
bool v60;
if (!(v59)) goto block261;
v60 = ((b60) > (16));
goto block262;
block261:
v60 = v59;
block262:
{
bool v61;
bool b12;
bool b13;
bool b14;
bool v834;
b12 = v60;
b13 = ((b37) == ((b60) - (1)));
b14 = ((gea_arg_0->hoverTarget) == ((300) + (b8)));
v834 = b15;
if (!(v834)) goto block264;
v61 = v834;
goto block265;
block264:
v61 = (b12);
block265:
if (v61) goto block269;
{
bool v62;
v62 = (b13);
if (!(v62)) goto block131;
}
block269:
{
long long v63;
if (!(b15)) goto block273;
{
long long v839;
v839 = gea_body_fn_decl_f19_1816((b8));
v63 = v839;
goto block274;
}
block273:
v63 = (10);
block274:
{
long long b9;
double b10;
long long b11;
b9 = v63;
b10 = (((b38) + (54)) - (2));
b11 = ((b9) + (4));
if (!(b29)) goto block276;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, (b10), (static_cast<long long>((414)) + (58)), (b11), (18), (3), (4071441151));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
{ auto&& v851 = (static_cast<long long>((414)) + (67));
gea_body_fn_decl_f11_813(gea_arg_1, ((b10) + (2)), v851, (((b10) + (b11)) - (2)), v851, (2), (4059031807));
}
goto block131;
block276:
if (!(b14)) goto block279;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_616(gea_arg_1, ((b10) + (1)), (static_cast<long long>((414)) + (60)), ((b11) - (2)), (14), (3), (4083819007));
goto block131;
block279:
if (!(b15)) goto block131;
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_699(gea_arg_1, (((b38) + (54)) + (gea::float64Product((b9) * (0.5)))), (static_cast<long long>((414)) + (67)), (1.8), (2980880639));
goto block131;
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
block134:
{
std::string v870;
long long b0;
gea_body_fn_decl_f17_47_stable_borrow(gea_arg_1, (16), (582), (1048), (32), (5), (4075874815), (3402021887));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
v870 = gea_body_fn_decl_f0_672_stable_borrow(gea_this, gea_arg_0);
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, std::move(v870), (static_cast<long long>((16)) + (12)), ((582) + (19.5)), (9), (1549755391), (gea::Optional<double>{(0)}), (gea::Optional<double>{(1)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("CHAIN"), (static_cast<long long>((478)) - (8)), ((582) + (19.5)), (8.5), (1549755391), (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f13_37_stable_borrow(gea_arg_1, (478), (587), (204), (22), (gea::Optional<bool>{(false)}), (gea::Optional<double>{(4)}));
b0 = (0);
block284:
if (!(((b0)) < 6LL)) goto block288;
{
long long v885;
std::string v887;
v885 = (478) + ((b0) * (34));
v887 = gea_body_fn_decl_f3_797((b0));
{ auto&& v895 = (gea::Optional<bool>{(false)});
gea_body_fn_decl_f13_99_stable_borrow(gea_arg_1, v885, (587), (34), (22), std::move(v887), ((gea_arg_0->chainMode) == (b0)), ((gea_arg_0->hoverTarget) == ((60) + (b0))), v895, (gea::Optional<double>{(4083819007)}), (gea::Optional<double>{(8.5)}), v895);
}
b0 = ((b0) + 1);
goto block284;
}
block288:
{
std::string v64;
bool b63;
b63 = ((gea_arg_0->quantize) != (0));
if (!(b63)) goto block290;
gea::detail::assignString(v64, ("Q: BAR"));
goto block291;
block290:
gea::detail::assignString(v64, ("Q: IMM"));
block291:
{
long long v65;
bool v904;
bool v906;
v904 = b63;
v906 = (gea_arg_0->hoverTarget) == (26);
if (!(b63)) goto block293;
v65 = (4059031807);
goto block294;
block293:
v65 = (0);
block294:
gea_body_fn_decl_f15_39_stable_borrow(gea_arg_1, (692), (587), (76), (22), std::move(v64), v904, v906, (false), (gea::Optional<double>{(1923642879)}), (gea::Optional<double>{(8.5)}), (gea::Optional<double>{(4)}), (gea::Optional<bool>{(false)}), (gea::Optional<double>{v65}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("L"), (static_cast<long long>((816)) - (6)), (static_cast<long long>((589)) + (5)), (8), (1549755391), (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f8_21_stable_borrow(gea_arg_1, (816), (static_cast<long long>((589)) - (2)), (108), (7), (gea_arg_0->envL), (gea::Optional<double>{(14)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_1066_stable_borrow(gea_arg_1, ("R"), (static_cast<long long>((816)) + (122)), (static_cast<long long>((589)) + (5)), (8), (1549755391), (gea::Optional<double>{(2)}), (gea::Optional<double>{(1)}));
gea_body_fn_decl_f8_21_stable_borrow(gea_arg_1, (static_cast<long long>((816)) + (128)), (static_cast<long long>((589)) - (2)), (108), (7), (gea_arg_0->envR), (gea::Optional<double>{(14)}));
if (!(static_cast<bool>(gea_arg_1))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f11_853(gea_arg_1, (816), (static_cast<long long>((589)) + (10)), (236), (3), (gea_arg_0->cycleProgress), (1.5), (3637890303), (4083819007));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f0_1404_stable_borrow(gea_this, gea_arg_0, gea_arg_1);
gea_arg_0->dirty = (0);
if (!(static_cast<bool>(gea_arg_0->dirtyRegion))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f7_427(gea_arg_0->dirtyRegion);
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
void gea_body_fn_decl_f0_2840(const gea::Ref<gea_class_decl_f0_669>& gea_this, gea::Ref<gea_class_decl_f3_1320> gea_arg_0, gea::Ref<gea_class_decl_f11_115> gea_arg_1) {
return gea_body_fn_decl_f0_2840_stable_borrow(gea_this, gea_arg_0, gea_arg_1);
}
gea::Ref<gea_class_decl_f18_646> gea_body_fn_decl_f20_74(const gea::Ref<gea_class_decl_f20_49>& ) {

return (gea_global_decl_f18_646.construct());
}
gea::Ref<gea_class_decl_f0_669> gea_body_fn_decl_f20_81(const gea::Ref<gea_class_decl_f20_49>& ) {

return (gea_global_decl_f0_669.construct());
}
void gea_body_fn_decl_f20_88(const gea::Ref<gea_class_decl_f20_49>& gea_this) {
long long b0;
b0 = (0);
block1:
if (!(((b0)) < 32LL)) goto block5;
{
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f3_1320>>> v2;
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f11_115>>> v4;
v2 = gea_this->states;
gea::runtime::array::push(v2, (((void)((nullptr)), gea::Ref<gea_class_decl_f3_1320>{})));
v4 = gea_this->buffers;
gea::runtime::array::push(v4, (((void)((nullptr)), gea::Ref<gea_class_decl_f11_115>{})));
b0 = ((b0) + 1);
goto block1;
}
block5:
return;
}
long long gea_body_fn_decl_f20_196(const gea::Ref<gea_class_decl_f20_49>& gea_this) {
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
gea_this->states->setElementAtIndex(v7, (gea_global_decl_f3_1320.construct()));
v9 = b0;
gea_this->buffers->setElementAtIndex(v9, (gea_global_decl_f11_115.construct()));
return (b0);
}
block5:
return (-(1));
}
long long gea_body_fn_decl_f20_297(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3054(b0, (gea_arg_1));
return (1);
}
double gea_body_fn_decl_f20_332(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_4034_stable_borrow(gea_this->controller, b0, (gea_arg_1), (gea_arg_2), (gea::Optional<double>{(gea::bitwiseOr((gea_arg_3), (0)))}));
return (b0->revision);
}
double gea_body_fn_decl_f20_383(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_6451_stable_borrow(gea_this->controller, b0, (gea_arg_1), (gea_arg_2), (gea::Optional<double>{(gea::bitwiseOr((gea_arg_3), (0)))}));
return (b0->revision);
}
double gea_body_fn_decl_f20_434(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_7229_stable_borrow(gea_this->controller, b0);
return (b0->revision);
}
double gea_body_fn_decl_f20_470(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_7525_stable_borrow(gea_this->controller, b0);
return (b0->revision);
}
double gea_body_fn_decl_f20_506(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(gea_this->controller))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f18_7590_stable_borrow(gea_this->controller, b0, (gea_arg_1), (gea_arg_2), (gea_arg_3));
return (b0->revision);
}
long long gea_body_fn_decl_f20_554(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_5360(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2));
return (1);
}
long long gea_body_fn_decl_f20_596(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_4804(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2));
return (1);
}
long long gea_body_fn_decl_f20_638(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_3957(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea::bitwiseOr((gea_arg_2), (0))), (gea::bitwiseOr((gea_arg_3), (0))), (gea::bitwiseOr((gea_arg_4), (0))), (gea::bitwiseOr((gea_arg_5), (0))), (gea::bitwiseOr((gea_arg_6), (0))), (gea_arg_7), (gea_arg_8));
return (1);
}
long long gea_body_fn_decl_f20_719(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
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
gea_body_fn_decl_f3_3595(b0);
}
block9:
return (1);
}
}
}
long long gea_body_fn_decl_f20_810(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f3_6166(b0, (gea::bitwiseOr((gea_arg_1), (0))), (gea_arg_2), (gea_arg_3), (gea::bitwiseOr((gea_arg_4), (0))), (gea::bitwiseOr((gea_arg_5), (0))), (gea::bitwiseOr((gea_arg_6), (0))), (gea::bitwiseOr((gea_arg_7), (0))), (gea_arg_8), (gea_arg_9), (gea_arg_10));
return (1);
}
double gea_body_fn_decl_f20_896(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f3_1320> b0;
gea::Ref<gea_class_decl_f11_115> b1;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b1 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
if ((b0 == nullptr)) goto block4;
{
bool v0;
v0 = ((b1 == nullptr));
if (v0) goto block4;
if (!(static_cast<bool>(gea_this->renderer))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f0_2840_stable_borrow(gea_this->renderer, b0, b1);
return (b1->count);
}
block4:
return (0);
}
double gea_body_fn_decl_f20_948(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->dirty);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_977(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->dirtyRegion)->isFull);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_1008(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->dirtyRegion)->x0);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_1039(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->dirtyRegion)->y0);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_1070(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
gea::Ref<gea_class_decl_f7_175> v4;
long long v5;
v4 = b0->dirtyRegion;
if (!(static_cast<bool>(v4))) gea::host::throwGetPropertyOfNullish<void>();
v5 = gea_body_fn_decl_f7_474(v4);
v0 = v5;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_1102(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
gea::Ref<gea_class_decl_f7_175> v4;
long long v5;
v4 = b0->dirtyRegion;
if (!(static_cast<bool>(v4))) gea::host::throwGetPropertyOfNullish<void>();
v5 = gea_body_fn_decl_f7_498(v4);
v0 = v5;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_1134(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->events)->count);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_1165(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f3_1320> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f16_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->types)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f20_1224(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f3_1320> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f16_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->idA)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f20_1283(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f3_1320> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f16_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->idB)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f20_1342(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f3_1320> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f16_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->idC)->elementIntegerAtIndex((b1)));
}
block7:
return (0);
}
double gea_body_fn_decl_f20_1401(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f3_1320> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f16_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->valA)->elementAtIndex((b1)));
}
block7:
return (0);
}
double gea_body_fn_decl_f20_1460(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f3_1320> b0;
long long b1;
bool v6;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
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
const gea::Ref<gea_class_decl_f16_55>* v10;
v9 = b1;
v10 = &(b0->events);
v1 = (v9 >= (std::as_const(*v10)->count));
if (v1) goto block7;
return ((std::as_const(*v10)->valB)->elementAtIndex((b1)));
}
block7:
return (0);
}
long long gea_body_fn_decl_f20_1519(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!((b0 == nullptr))) goto block3;
return (0);
block3:
{
gea::Ref<gea_class_decl_f16_55> v3;
v3 = b0->events;
if (!(static_cast<bool>(v3))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f16_223(v3);
return (1);
}
}
double gea_body_fn_decl_f20_1552(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f11_115> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->count);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_1581(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f11_115> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (((b0->overflowCount) + (b0->textOverflowCount)) + (b0->polyOverflowCount));
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_1620(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f20_1676(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f20_1732(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f20_1788(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f20_1844(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f20_1900(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f20_1956(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
long long gea_body_fn_decl_f20_2012(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
long long gea_body_fn_decl_f20_2068(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
long long gea_body_fn_decl_f20_2124(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
long long gea_body_fn_decl_f20_2180(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f20_2236(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f11_115> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->textArenaUsed);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_2265(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
double gea_body_fn_decl_f20_2321(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f11_115> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->polyUsed);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_2350(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
v1 = ((b1) < gea::integerBoundLess((b0->polyUsed)));
if (!(v1)) goto block8;
v2 = ((b0->polyX)->elementAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f20_2406(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f11_115> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_157(gea_this, (gea_arg_0)));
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
v1 = ((b1) < gea::integerBoundLess((b0->polyUsed)));
if (!(v1)) goto block8;
v2 = ((b0->polyY)->elementAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
double gea_body_fn_decl_f20_2462(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
double v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f3_4731(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_2499(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->selectedBank);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_2528(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->chainMode);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_2557(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->divisionIndex);
goto block3;
block2:
v0 = (4);
block3:
return v0;
}
double gea_body_fn_decl_f20_2586(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->activeLength);
goto block3;
block2:
v0 = (16);
block3:
return v0;
}
double gea_body_fn_decl_f20_2615(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->bypass);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_2644(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->presetIndex);
goto block3;
block2:
v0 = (2);
block3:
return v0;
}
double gea_body_fn_decl_f20_2673(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->presetModified);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_2702(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = (b0->openOverlay);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_2731(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
double v4;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v4 = gea_body_fn_decl_f3_2782(b0);
v0 = v4;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_2761(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
double v4;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v4 = gea_body_fn_decl_f3_2791(b0);
v0 = v4;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_2791(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
v0 = ((b0->envelopeCache)->computeCount);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f20_2822(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
bool v0;
gea::Ref<gea_class_decl_f3_1320> b0;
long long b1;
bool v7;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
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
v1 = (((b1)) < 256LL);
if (!(v1)) goto block8;
v2 = (((b0->envelopeCache)->curveL)->elementAtIndex((b1)));
goto block9;
}
block8:
v2 = (0);
block9:
return v2;
}
}
long long gea_body_fn_decl_f20_2878(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f3_4465(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_2915(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f3_4517(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_2952(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f3_4601(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_2989(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f3_4444(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f20_3026(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
long long v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
long long v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f3_4538(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (1);
block3:
return v0;
}
double gea_body_fn_decl_f20_3063(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
double v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f3_4559(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (1);
block3:
return v0;
}
double gea_body_fn_decl_f20_3100(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0, double gea_arg_1) {
double v0;
gea::Ref<gea_class_decl_f3_1320> b0;
if (!(static_cast<bool>(gea_this))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea_body_fn_decl_f20_118(gea_this, (gea_arg_0)));
if (!(!((b0 == nullptr)))) goto block2;
{
double v6;
if (!(static_cast<bool>(b0))) gea::host::throwGetPropertyOfNullish<void>();
v6 = gea_body_fn_decl_f3_4580(b0, (gea::bitwiseOr((gea_arg_1), (0))));
v0 = v6;
goto block3;
}
block2:
v0 = (-(1));
block3:
return v0;
}
long long gea_body_fn_decl_f20_3138(const gea::Ref<gea_class_decl_f20_49>& , double gea_arg_0) {

return (gea_body_fn_decl_f19_1656((gea::bitwiseOr((gea_arg_0), (0)))));
}
long long gea_body_fn_decl_f20_3153(const gea::Ref<gea_class_decl_f20_49>& , double gea_arg_0) {

return (gea_body_fn_decl_f19_1708((gea::bitwiseOr((gea_arg_0), (0)))));
}
double gea_body_fn_decl_f20_3168(const gea::Ref<gea_class_decl_f20_49>& , double gea_arg_0) {

return (gea_body_fn_decl_f19_1778((gea::bitwiseOr((gea_arg_0), (0)))));
}
long long gea_body_fn_decl_f20_3183(const gea::Ref<gea_class_decl_f20_49>& , double gea_arg_0) {

return (gea_body_fn_decl_f19_1816((gea::bitwiseOr((gea_arg_0), (0)))));
}
[[maybe_unused]] void gea_body_region_node_f20_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f20_49>()> v0;
gea::CallableObject<double()> v2;
gea::CallableObject<double(double)> v3;
gea::CallableObject<double(double, double)> v4;
gea::CallableObject<double(double, double, double, double)> v5;
gea::CallableObject<double(double, double, double, double)> v6;
gea::CallableObject<double(double)> v7;
gea::CallableObject<double(double)> v8;
gea::CallableObject<double(double, double, double, double)> v9;
gea::CallableObject<double(double, double, double)> v10;
gea::CallableObject<double(double, double, double)> v11;
gea::CallableObject<double(double, double, double, double, double, double, double, double, double)> v12;
gea::CallableObject<double(double, double)> v13;
gea::CallableObject<double(double, double, double, double, double, double, double, double, double, double, double)> v14;
gea::CallableObject<double(double)> v15;
gea::CallableObject<double(double)> v16;
gea::CallableObject<double(double)> v17;
gea::CallableObject<double(double)> v18;
gea::CallableObject<double(double)> v19;
gea::CallableObject<double(double)> v20;
gea::CallableObject<double(double)> v21;
gea::CallableObject<double(double)> v22;
gea::CallableObject<double(double, double)> v23;
gea::CallableObject<double(double, double)> v24;
gea::CallableObject<double(double, double)> v25;
gea::CallableObject<double(double, double)> v26;
gea::CallableObject<double(double, double)> v27;
gea::CallableObject<double(double, double)> v28;
gea::CallableObject<double(double)> v29;
gea::CallableObject<double(double)> v30;
gea::CallableObject<double(double)> v31;
gea::CallableObject<double(double, double)> v32;
gea::CallableObject<double(double, double)> v33;
gea::CallableObject<double(double, double)> v34;
gea::CallableObject<double(double, double)> v35;
gea::CallableObject<double(double, double)> v36;
gea::CallableObject<double(double, double)> v37;
gea::CallableObject<double(double, double)> v38;
gea::CallableObject<double(double, double)> v39;
gea::CallableObject<double(double, double)> v40;
gea::CallableObject<double(double, double)> v41;
gea::CallableObject<double(double, double)> v42;
gea::CallableObject<double(double)> v43;
gea::CallableObject<double(double, double)> v44;
gea::CallableObject<double(double)> v45;
gea::CallableObject<double(double, double)> v46;
gea::CallableObject<double(double, double)> v47;
gea::CallableObject<double(double, double)> v48;
gea::CallableObject<double(double)> v49;
gea::CallableObject<double(double)> v50;
gea::CallableObject<double(double)> v51;
gea::CallableObject<double(double)> v52;
gea::CallableObject<double(double)> v53;
gea::CallableObject<double(double)> v54;
gea::CallableObject<double(double)> v55;
gea::CallableObject<double(double)> v56;
gea::CallableObject<double(double)> v57;
gea::CallableObject<double(double)> v58;
gea::CallableObject<double(double)> v59;
gea::CallableObject<double(double, double)> v60;
gea::CallableObject<double(double, double)> v61;
gea::CallableObject<double(double, double)> v62;
gea::CallableObject<double(double, double)> v63;
gea::CallableObject<double(double, double)> v64;
gea::CallableObject<double(double, double)> v65;
gea::CallableObject<double(double, double)> v66;
gea::CallableObject<double(double, double)> v67;
gea::CallableObject<double(double)> v68;
gea::CallableObject<double(double)> v69;
gea::CallableObject<double(double)> v70;
gea::CallableObject<double(double)> v71;
gea::Ref<gea_record_type_553> v72;
gea_global_decl_f20_46 = (32);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f20_49>()>{&gea_construct_decl_f20_49_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f20_49>()};
gea_global_decl_f20_49 = std::move(v0);
gea_global_decl_f20_3200 = (gea_global_decl_f20_49.construct());
v2 = gea::CallableObject<double()>{&gea_body_fn_decl_f20_3212_thunk, nullptr};
v3 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3221_thunk, nullptr};
v4 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3234_thunk, nullptr};
v5 = gea::CallableObject<double(double, double, double, double)>{&gea_body_fn_decl_f20_3251_thunk, nullptr};
v6 = gea::CallableObject<double(double, double, double, double)>{&gea_body_fn_decl_f20_3276_thunk, nullptr};
v7 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3301_thunk, nullptr};
v8 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3314_thunk, nullptr};
v9 = gea::CallableObject<double(double, double, double, double)>{&gea_body_fn_decl_f20_3327_thunk, nullptr};
v10 = gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f20_3352_thunk, nullptr};
v11 = gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f20_3373_thunk, nullptr};
v12 = gea::CallableObject<double(double, double, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f20_3394_thunk, nullptr};
v13 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3439_thunk, nullptr};
v14 = gea::CallableObject<double(double, double, double, double, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f20_3456_thunk, nullptr};
v15 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3509_thunk, nullptr};
v16 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3522_thunk, nullptr};
v17 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3535_thunk, nullptr};
v18 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3548_thunk, nullptr};
v19 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3561_thunk, nullptr};
v20 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3574_thunk, nullptr};
v21 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3587_thunk, nullptr};
v22 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3600_thunk, nullptr};
v23 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3613_thunk, nullptr};
v24 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3630_thunk, nullptr};
v25 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3647_thunk, nullptr};
v26 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3664_thunk, nullptr};
v27 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3681_thunk, nullptr};
v28 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3698_thunk, nullptr};
v29 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3715_thunk, nullptr};
v30 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3728_thunk, nullptr};
v31 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3741_thunk, nullptr};
v32 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3754_thunk, nullptr};
v33 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3771_thunk, nullptr};
v34 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3788_thunk, nullptr};
v35 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3805_thunk, nullptr};
v36 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3822_thunk, nullptr};
v37 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3839_thunk, nullptr};
v38 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3856_thunk, nullptr};
v39 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3873_thunk, nullptr};
v40 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3890_thunk, nullptr};
v41 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3907_thunk, nullptr};
v42 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3924_thunk, nullptr};
v43 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3941_thunk, nullptr};
v44 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3954_thunk, nullptr};
v45 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_3971_thunk, nullptr};
v46 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_3984_thunk, nullptr};
v47 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4001_thunk, nullptr};
v48 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4018_thunk, nullptr};
v49 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4035_thunk, nullptr};
v50 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4048_thunk, nullptr};
v51 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4061_thunk, nullptr};
v52 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4074_thunk, nullptr};
v53 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4087_thunk, nullptr};
v54 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4100_thunk, nullptr};
v55 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4113_thunk, nullptr};
v56 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4126_thunk, nullptr};
v57 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4139_thunk, nullptr};
v58 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4152_thunk, nullptr};
v59 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4165_thunk, nullptr};
v60 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4178_thunk, nullptr};
v61 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4195_thunk, nullptr};
v62 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4212_thunk, nullptr};
v63 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4229_thunk, nullptr};
v64 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4246_thunk, nullptr};
v65 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4263_thunk, nullptr};
v66 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4280_thunk, nullptr};
v67 = gea::CallableObject<double(double, double)>{&gea_body_fn_decl_f20_4297_thunk, nullptr};
v68 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4314_thunk, nullptr};
v69 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4327_thunk, nullptr};
v70 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4340_thunk, nullptr};
v71 = gea::CallableObject<double(double)>{&gea_body_fn_decl_f20_4353_thunk, nullptr};
v72 = gea::makeRef<gea_record_type_553>();
v72->morse_ui_create = std::move(v2);
v72->morse_ui_destroy = std::move(v3);
v72->morse_ui_set_time_ms = std::move(v4);
v72->morse_ui_pointer_down = std::move(v5);
v72->morse_ui_pointer_move = std::move(v6);
v72->morse_ui_pointer_up = std::move(v7);
v72->morse_ui_pointer_cancel = std::move(v8);
v72->morse_ui_wheel = std::move(v9);
v72->morse_ui_set_host_param = std::move(v10);
v72->morse_ui_set_knob = std::move(v11);
v72->morse_ui_sync_step = std::move(v12);
v72->morse_ui_set_playhead = std::move(v13);
v72->morse_ui_update_telemetry = std::move(v14);
v72->morse_ui_render = std::move(v15);
v72->morse_ui_is_dirty = std::move(v16);
v72->morse_ui_dirty_is_full = std::move(v17);
v72->morse_ui_dirty_x = std::move(v18);
v72->morse_ui_dirty_y = std::move(v19);
v72->morse_ui_dirty_w = std::move(v20);
v72->morse_ui_dirty_h = std::move(v21);
v72->morse_ui_event_count = std::move(v22);
v72->morse_ui_event_type = std::move(v23);
v72->morse_ui_event_id_a = std::move(v24);
v72->morse_ui_event_id_b = std::move(v25);
v72->morse_ui_event_id_c = std::move(v26);
v72->morse_ui_event_val_a = std::move(v27);
v72->morse_ui_event_val_b = std::move(v28);
v72->morse_ui_events_clear = std::move(v29);
v72->morse_ui_cmd_count = std::move(v30);
v72->morse_ui_cmd_overflow = std::move(v31);
v72->morse_ui_cmd_opcode = std::move(v32);
v72->morse_ui_cmd_x = std::move(v33);
v72->morse_ui_cmd_y = std::move(v34);
v72->morse_ui_cmd_w = std::move(v35);
v72->morse_ui_cmd_h = std::move(v36);
v72->morse_ui_cmd_p0 = std::move(v37);
v72->morse_ui_cmd_p1 = std::move(v38);
v72->morse_ui_cmd_color = std::move(v39);
v72->morse_ui_cmd_color2 = std::move(v40);
v72->morse_ui_cmd_text_offset = std::move(v41);
v72->morse_ui_cmd_text_length = std::move(v42);
v72->morse_ui_text_arena_used = std::move(v43);
v72->morse_ui_text_arena_char = std::move(v44);
v72->morse_ui_poly_used = std::move(v45);
v72->morse_ui_poly_x = std::move(v46);
v72->morse_ui_poly_y = std::move(v47);
v72->morse_ui_get_knob = std::move(v48);
v72->morse_ui_get_bank = std::move(v49);
v72->morse_ui_get_chain = std::move(v50);
v72->morse_ui_get_division = std::move(v51);
v72->morse_ui_get_length = std::move(v52);
v72->morse_ui_get_bypass = std::move(v53);
v72->morse_ui_get_preset = std::move(v54);
v72->morse_ui_get_preset_modified = std::move(v55);
v72->morse_ui_get_overlay = std::move(v56);
v72->morse_ui_get_undo_depth = std::move(v57);
v72->morse_ui_get_redo_depth = std::move(v58);
v72->morse_ui_get_env_compute_count = std::move(v59);
v72->morse_ui_get_env_curve_l = std::move(v60);
v72->morse_ui_get_step_mode = std::move(v61);
v72->morse_ui_get_step_tie = std::move(v62);
v72->morse_ui_get_step_staccato = std::move(v63);
v72->morse_ui_get_step_enabled = std::move(v64);
v72->morse_ui_get_step_ratchet = std::move(v65);
v72->morse_ui_get_step_level = std::move(v66);
v72->morse_ui_get_step_gate_override = std::move(v67);
v72->morse_ui_layout_knob_cx = std::move(v68);
v72->morse_ui_layout_knob_cy = std::move(v69);
v72->morse_ui_layout_step_x = std::move(v70);
v72->morse_ui_layout_tie_gap_w = std::move(v71);
gea_global_decl_f20_3207 = std::move(v72);
gea_global_decl_f20_4366 = (gea::makeRef<gea::TypedArray<uint8_t>>(gea::detail::typedArrayLengthIndex(gea::detail::toIntegerOrInfinity((0)))));
if (!(((gea_global_decl_f20_4366->length())) > 0LL)) goto block3;
{
gea::Ref<gea_record_type_553> v76;
long long b0;
gea::Ref<gea_record_type_553> v78;
gea::Ref<gea_record_type_553> v80;
gea::Ref<gea_record_type_553> v82;
gea::Ref<gea_record_type_553> v84;
gea::Ref<gea_record_type_553> v86;
gea::Ref<gea_record_type_553> v88;
gea::Ref<gea_record_type_553> v90;
gea::Ref<gea_record_type_553> v92;
gea::Ref<gea_record_type_553> v94;
gea::Ref<gea_record_type_553> v97;
gea::Ref<gea_record_type_553> v99;
gea::Ref<gea_record_type_553> v102;
double v104;
gea::Ref<gea_record_type_553> v105;
double v107;
double v108;
gea::Ref<gea_record_type_553> v109;
long long v111;
double v112;
gea::Ref<gea_record_type_553> v113;
long long v115;
double v116;
gea::Ref<gea_record_type_553> v117;
long long v119;
double v120;
gea::Ref<gea_record_type_553> v121;
long long v123;
double v124;
gea::Ref<gea_record_type_553> v125;
long long v127;
double v128;
gea::Ref<gea_record_type_553> v129;
double v131;
double v132;
gea::Ref<gea_record_type_553> v133;
long long v135;
double v136;
gea::Ref<gea_record_type_553> v137;
long long v139;
double v140;
gea::Ref<gea_record_type_553> v141;
long long v143;
double v144;
gea::Ref<gea_record_type_553> v145;
long long v147;
double v148;
gea::Ref<gea_record_type_553> v149;
double v151;
double v152;
gea::Ref<gea_record_type_553> v153;
double v155;
double v156;
gea::Ref<gea_record_type_553> v157;
long long v159;
double v160;
gea::Ref<gea_record_type_553> v161;
double v163;
double v164;
gea::Ref<gea_record_type_553> v165;
double v167;
double v168;
gea::Ref<gea_record_type_553> v169;
long long v171;
double v172;
gea::Ref<gea_record_type_553> v173;
double v175;
double v176;
gea::Ref<gea_record_type_553> v177;
double v179;
double v180;
gea::Ref<gea_record_type_553> v181;
double v183;
double v184;
gea::Ref<gea_record_type_553> v185;
double v187;
double v188;
gea::Ref<gea_record_type_553> v189;
double v191;
double v192;
gea::Ref<gea_record_type_553> v193;
double v195;
double v196;
gea::Ref<gea_record_type_553> v197;
long long v199;
double v200;
gea::Ref<gea_record_type_553> v201;
long long v203;
double v204;
gea::Ref<gea_record_type_553> v205;
long long v207;
double v208;
gea::Ref<gea_record_type_553> v209;
long long v211;
double v212;
gea::Ref<gea_record_type_553> v213;
double v215;
double v216;
gea::Ref<gea_record_type_553> v217;
long long v219;
double v220;
gea::Ref<gea_record_type_553> v221;
double v223;
double v224;
gea::Ref<gea_record_type_553> v225;
double v227;
double v228;
gea::Ref<gea_record_type_553> v229;
double v231;
double v232;
gea::Ref<gea_record_type_553> v233;
double v235;
double v236;
gea::Ref<gea_record_type_553> v237;
double v239;
double v240;
gea::Ref<gea_record_type_553> v241;
double v243;
double v244;
gea::Ref<gea_record_type_553> v245;
double v247;
double v248;
gea::Ref<gea_record_type_553> v249;
double v251;
double v252;
gea::Ref<gea_record_type_553> v253;
double v255;
double v256;
gea::Ref<gea_record_type_553> v257;
double v259;
double v260;
gea::Ref<gea_record_type_553> v261;
double v263;
double v264;
gea::Ref<gea_record_type_553> v265;
double v267;
double v268;
gea::Ref<gea_record_type_553> v269;
double v271;
double v272;
gea::Ref<gea_record_type_553> v273;
double v275;
double v276;
gea::Ref<gea_record_type_553> v277;
double v279;
double v280;
gea::Ref<gea_record_type_553> v281;
double v283;
double v284;
gea::Ref<gea_record_type_553> v285;
long long v287;
double v288;
gea::Ref<gea_record_type_553> v289;
long long v291;
double v292;
gea::Ref<gea_record_type_553> v293;
long long v295;
double v296;
gea::Ref<gea_record_type_553> v297;
long long v299;
double v300;
gea::Ref<gea_record_type_553> v301;
long long v303;
double v304;
gea::Ref<gea_record_type_553> v305;
double v307;
double v308;
gea::Ref<gea_record_type_553> v309;
double v311;
double v312;
gea::Ref<gea_record_type_553> v313;
long long v314;
double v315;
gea::Ref<gea_record_type_553> v316;
long long v317;
double v318;
gea::Ref<gea_record_type_553> v319;
double v320;
double v321;
gea::Ref<gea_record_type_553> v322;
long long v323;
double v324;
gea::Ref<gea_record_type_553> v325;
long long v327;
double b1;
v76 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v76))) gea::host::throwGetPropertyOfNullish<void>();
b0 = (gea::requireIntegralCallResult(gea_body_fn_decl_f20_3212(), 33LL));
v78 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v78))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3234((b0), (0));
v80 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v80))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3251((b0), (0), (0), (0));
v82 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v82))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3276((b0), (0), (0), (0));
v84 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v84))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3301((b0));
v86 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v86))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3314((b0));
v88 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v88))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3327((b0), (0), (0), (0));
v90 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v90))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3352((b0), (108), (0.5));
v92 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v92))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3373((b0), (0), (0.5));
v94 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v94))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3394((b0), (0), (0), (0), (1), (0), (1), (1), (-(1)));
v97 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v97))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3439((b0), (0));
v99 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v99))) gea::host::throwGetPropertyOfNullish<void>();
gea_body_fn_decl_f20_3456((b0), (0), (0), (0), (0), (-(1)), (0), (0), (120), (0), (0));
v102 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v102))) gea::host::throwGetPropertyOfNullish<void>();
v104 = gea_body_fn_decl_f20_3509((b0));
v105 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v105))) gea::host::throwGetPropertyOfNullish<void>();
v107 = gea_body_fn_decl_f20_3522((b0));
v108 = v104 + v107;
v109 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v109))) gea::host::throwGetPropertyOfNullish<void>();
v111 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3535((b0)), 1LL);
v112 = v108 + v111;
v113 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v113))) gea::host::throwGetPropertyOfNullish<void>();
v115 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3548((b0)), 42LL);
v116 = v112 + v115;
v117 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v117))) gea::host::throwGetPropertyOfNullish<void>();
v119 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3561((b0)), 584LL);
v120 = v116 + v119;
v121 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v121))) gea::host::throwGetPropertyOfNullish<void>();
v123 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3574((b0)), 1164LL);
v124 = v120 + v123;
v125 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v125))) gea::host::throwGetPropertyOfNullish<void>();
v127 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3587((b0)), 1372LL);
v128 = v124 + v127;
v129 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v129))) gea::host::throwGetPropertyOfNullish<void>();
v131 = gea_body_fn_decl_f20_3600((b0));
v132 = v128 + v131;
v133 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v133))) gea::host::throwGetPropertyOfNullish<void>();
v135 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3613((b0), (0)), 2147483648LL);
v136 = v132 + v135;
v137 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v137))) gea::host::throwGetPropertyOfNullish<void>();
v139 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3630((b0), (0)), 2147483648LL);
v140 = v136 + v139;
v141 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v141))) gea::host::throwGetPropertyOfNullish<void>();
v143 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3647((b0), (0)), 2147483648LL);
v144 = v140 + v143;
v145 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v145))) gea::host::throwGetPropertyOfNullish<void>();
v147 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3664((b0), (0)), 2147483648LL);
v148 = v144 + v147;
v149 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v149))) gea::host::throwGetPropertyOfNullish<void>();
v151 = gea_body_fn_decl_f20_3681((b0), (0));
v152 = v148 + v151;
v153 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v153))) gea::host::throwGetPropertyOfNullish<void>();
v155 = gea_body_fn_decl_f20_3698((b0), (0));
v156 = v152 + v155;
v157 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v157))) gea::host::throwGetPropertyOfNullish<void>();
v159 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3715((b0)), 1LL);
v160 = v156 + v159;
v161 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v161))) gea::host::throwGetPropertyOfNullish<void>();
v163 = gea_body_fn_decl_f20_3728((b0));
v164 = v160 + v163;
v165 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v165))) gea::host::throwGetPropertyOfNullish<void>();
v167 = gea_body_fn_decl_f20_3741((b0));
v168 = v164 + v167;
v169 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v169))) gea::host::throwGetPropertyOfNullish<void>();
v171 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3754((b0), (0)), 2147483648LL);
v172 = v168 + v171;
v173 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v173))) gea::host::throwGetPropertyOfNullish<void>();
v175 = gea_body_fn_decl_f20_3771((b0), (0));
v176 = v172 + v175;
v177 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v177))) gea::host::throwGetPropertyOfNullish<void>();
v179 = gea_body_fn_decl_f20_3788((b0), (0));
v180 = v176 + v179;
v181 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v181))) gea::host::throwGetPropertyOfNullish<void>();
v183 = gea_body_fn_decl_f20_3805((b0), (0));
v184 = v180 + v183;
v185 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v185))) gea::host::throwGetPropertyOfNullish<void>();
v187 = gea_body_fn_decl_f20_3822((b0), (0));
v188 = v184 + v187;
v189 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v189))) gea::host::throwGetPropertyOfNullish<void>();
v191 = gea_body_fn_decl_f20_3839((b0), (0));
v192 = v188 + v191;
v193 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v193))) gea::host::throwGetPropertyOfNullish<void>();
v195 = gea_body_fn_decl_f20_3856((b0), (0));
v196 = v192 + v195;
v197 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v197))) gea::host::throwGetPropertyOfNullish<void>();
v199 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3873((b0), (0)), 4294967295LL);
v200 = v196 + v199;
v201 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v201))) gea::host::throwGetPropertyOfNullish<void>();
v203 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3890((b0), (0)), 4294967295LL);
v204 = v200 + v203;
v205 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v205))) gea::host::throwGetPropertyOfNullish<void>();
v207 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3907((b0), (0)), 2147483648LL);
v208 = v204 + v207;
v209 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v209))) gea::host::throwGetPropertyOfNullish<void>();
v211 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3924((b0), (0)), 2147483648LL);
v212 = v208 + v211;
v213 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v213))) gea::host::throwGetPropertyOfNullish<void>();
v215 = gea_body_fn_decl_f20_3941((b0));
v216 = v212 + v215;
v217 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v217))) gea::host::throwGetPropertyOfNullish<void>();
v219 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3954((b0), (0)), 255LL);
v220 = v216 + v219;
v221 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v221))) gea::host::throwGetPropertyOfNullish<void>();
v223 = gea_body_fn_decl_f20_3971((b0));
v224 = v220 + v223;
v225 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v225))) gea::host::throwGetPropertyOfNullish<void>();
v227 = gea_body_fn_decl_f20_3984((b0), (0));
v228 = v224 + v227;
v229 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v229))) gea::host::throwGetPropertyOfNullish<void>();
v231 = gea_body_fn_decl_f20_4001((b0), (0));
v232 = v228 + v231;
v233 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v233))) gea::host::throwGetPropertyOfNullish<void>();
v235 = gea_body_fn_decl_f20_4018((b0), (0));
v236 = v232 + v235;
v237 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v237))) gea::host::throwGetPropertyOfNullish<void>();
v239 = gea_body_fn_decl_f20_4035((b0));
v240 = v236 + v239;
v241 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v241))) gea::host::throwGetPropertyOfNullish<void>();
v243 = gea_body_fn_decl_f20_4048((b0));
v244 = v240 + v243;
v245 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v245))) gea::host::throwGetPropertyOfNullish<void>();
v247 = gea_body_fn_decl_f20_4061((b0));
v248 = v244 + v247;
v249 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v249))) gea::host::throwGetPropertyOfNullish<void>();
v251 = gea_body_fn_decl_f20_4074((b0));
v252 = v248 + v251;
v253 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v253))) gea::host::throwGetPropertyOfNullish<void>();
v255 = gea_body_fn_decl_f20_4087((b0));
v256 = v252 + v255;
v257 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v257))) gea::host::throwGetPropertyOfNullish<void>();
v259 = gea_body_fn_decl_f20_4100((b0));
v260 = v256 + v259;
v261 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v261))) gea::host::throwGetPropertyOfNullish<void>();
v263 = gea_body_fn_decl_f20_4113((b0));
v264 = v260 + v263;
v265 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v265))) gea::host::throwGetPropertyOfNullish<void>();
v267 = gea_body_fn_decl_f20_4126((b0));
v268 = v264 + v267;
v269 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v269))) gea::host::throwGetPropertyOfNullish<void>();
v271 = gea_body_fn_decl_f20_4139((b0));
v272 = v268 + v271;
v273 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v273))) gea::host::throwGetPropertyOfNullish<void>();
v275 = gea_body_fn_decl_f20_4152((b0));
v276 = v272 + v275;
v277 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v277))) gea::host::throwGetPropertyOfNullish<void>();
v279 = gea_body_fn_decl_f20_4165((b0));
v280 = v276 + v279;
v281 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v281))) gea::host::throwGetPropertyOfNullish<void>();
v283 = gea_body_fn_decl_f20_4178((b0), (0));
v284 = v280 + v283;
v285 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v285))) gea::host::throwGetPropertyOfNullish<void>();
v287 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_4195((b0), (0)), 2LL);
v288 = v284 + v287;
v289 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v289))) gea::host::throwGetPropertyOfNullish<void>();
v291 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_4212((b0), (0)), 255LL);
v292 = v288 + v291;
v293 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v293))) gea::host::throwGetPropertyOfNullish<void>();
v295 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_4229((b0), (0)), 1LL);
v296 = v292 + v295;
v297 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v297))) gea::host::throwGetPropertyOfNullish<void>();
v299 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_4246((b0), (0)), 255LL);
v300 = v296 + v299;
v301 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v301))) gea::host::throwGetPropertyOfNullish<void>();
v303 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_4263((b0), (0)), 255LL);
v304 = v300 + v303;
v305 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v305))) gea::host::throwGetPropertyOfNullish<void>();
v307 = gea_body_fn_decl_f20_4280((b0), (0));
v308 = v304 + v307;
v309 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v309))) gea::host::throwGetPropertyOfNullish<void>();
v311 = gea_body_fn_decl_f20_4297((b0), (0));
v312 = v308 + v311;
v313 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v313))) gea::host::throwGetPropertyOfNullish<void>();
v314 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_4314((0)), 878LL);
v315 = v312 + v314;
v316 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v316))) gea::host::throwGetPropertyOfNullish<void>();
v317 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_4327((0)), 164LL);
v318 = v315 + v317;
v319 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v319))) gea::host::throwGetPropertyOfNullish<void>();
v320 = gea_body_fn_decl_f20_4340((0));
v321 = v318 + v320;
v322 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v322))) gea::host::throwGetPropertyOfNullish<void>();
v323 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_4353((0)), 16LL);
v324 = v321 + v323;
v325 = gea_global_decl_f20_3207;
if (!(static_cast<bool>(v325))) gea::host::throwGetPropertyOfNullish<void>();
v327 = gea::requireIntegralCallResult(gea_body_fn_decl_f20_3221((b0)), 1LL);
b1 = (v324 + v327);
gea::host::console::log(std::string(gea::host::console::inspect(static_cast<double>((b1)))));
}
block3:
return;
}
double gea_body_fn_decl_f20_3212() {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_196(v0));
}
double gea_body_fn_decl_f20_3221(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_248(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3234(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_297(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3251(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_332(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f20_3276(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_383(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f20_3301(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_434(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3314(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_470(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3327(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_506(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3)));
}
double gea_body_fn_decl_f20_3352(double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_554(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2)));
}
double gea_body_fn_decl_f20_3373(double gea_arg_0, double gea_arg_1, double gea_arg_2) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_596(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2)));
}
double gea_body_fn_decl_f20_3394(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_638(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (gea_arg_5), (gea_arg_6), (gea_arg_7), (gea_arg_8)));
}
double gea_body_fn_decl_f20_3439(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_719(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3456(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, double gea_arg_7, double gea_arg_8, double gea_arg_9, double gea_arg_10) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_810(v0, (gea_arg_0), (gea_arg_1), (gea_arg_2), (gea_arg_3), (gea_arg_4), (gea_arg_5), (gea_arg_6), (gea_arg_7), (gea_arg_8), (gea_arg_9), (gea_arg_10)));
}
double gea_body_fn_decl_f20_3509(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_896(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3522(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_948(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3535(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_977(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3548(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1008(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3561(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1039(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3574(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1070(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3587(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1102(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3600(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1134(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3613(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1165(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3630(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1224(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3647(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1283(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3664(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1342(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3681(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1401(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3698(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1460(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3715(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1519(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3728(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1552(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3741(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1581(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3754(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1620(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3771(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1676(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3788(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1732(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3805(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1788(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3822(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1844(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3839(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1900(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3856(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_1956(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3873(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2012(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3890(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2068(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3907(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2124(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3924(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2180(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3941(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2236(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3954(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2265(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_3971(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2321(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_3984(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2350(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4001(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2406(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4018(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2462(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4035(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2499(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4048(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2528(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4061(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2557(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4074(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2586(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4087(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2615(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4100(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2644(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4113(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2673(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4126(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2702(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4139(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2731(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4152(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2761(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4165(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2791(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4178(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2822(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4195(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2878(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4212(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2915(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4229(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2952(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4246(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_2989(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4263(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_3026(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4280(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_3063(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4297(double gea_arg_0, double gea_arg_1) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_3100(v0, (gea_arg_0), (gea_arg_1)));
}
double gea_body_fn_decl_f20_4314(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_3138(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4327(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_3153(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4340(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_3168(v0, (gea_arg_0)));
}
double gea_body_fn_decl_f20_4353(double gea_arg_0) {
gea::Ref<gea_class_decl_f20_49> v0;
v0 = gea_global_decl_f20_3200;
if (!(static_cast<bool>(v0))) gea::host::throwGetPropertyOfNullish<void>();
return (gea_body_fn_decl_f20_3183(v0, (gea_arg_0)));
}
void gea_body_fn_decl_f7_208(const gea::Ref<gea_class_decl_f7_175>& gea_this, long long gea_arg_0, long long gea_arg_1) {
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
void gea_body_fn_decl_f7_261(const gea::Ref<gea_class_decl_f7_175>& gea_this, long long gea_arg_0, long long gea_arg_1, long long gea_arg_2, long long gea_arg_3) {
long long b0;
long long b1;
long long b2;
long long b3;
b0 = gea_arg_0;
b1 = gea_arg_1;
b2 = gea_arg_2;
b3 = gea_arg_3;
if (((b2)) <= 0LL) goto block4;
{
bool v0;
v0 = (((b3)) <= 0LL);
if (v0) goto block4;
if (!(((gea_this->hasDirty)) == 0LL)) goto block9;
gea_this->hasDirty = (1);
gea_this->isFull = (0);
gea_this->x0 = (b0);
gea_this->y0 = (b1);
gea_this->x1 = ((b0) + (b2));
gea_this->y1 = ((b1) + (b3));
return;
block9:
if (!(((gea_this->isFull)) != 0LL)) goto block12;
return;
block12:
{
long long b4;
long long b5;
b4 = ((b0) + (b2));
b5 = ((b1) + (b3));
if (!((b0) < (gea_this->x0))) goto block15;
gea_this->x0 = (b0);
block15:
if (!((b1) < (gea_this->y0))) goto block18;
gea_this->y0 = (b1);
block18:
if (!((b4) > (gea_this->x1))) goto block21;
gea_this->x1 = (b4);
block21:
if (!((b5) > (gea_this->y1))) goto block24;
gea_this->y1 = (b5);
block24:
return;
}
}
block4:
return;
}
void gea_body_fn_decl_f7_427(const gea::Ref<gea_class_decl_f7_175>& gea_this) {

gea_this->hasDirty = (0);
gea_this->isFull = (0);
gea_this->x0 = (0);
gea_this->y0 = (0);
gea_this->x1 = (0);
gea_this->y1 = (0);
return;
}
long long gea_body_fn_decl_f7_474(const gea::Ref<gea_class_decl_f7_175>& gea_this) {
long long v0;
if (!(((gea_this->hasDirty)) != 0LL)) goto block2;
v0 = ((gea_this->x1) - (gea_this->x0));
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
long long gea_body_fn_decl_f7_498(const gea::Ref<gea_class_decl_f7_175>& gea_this) {
long long v0;
if (!(((gea_this->hasDirty)) != 0LL)) goto block2;
v0 = ((gea_this->y1) - (gea_this->y0));
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
void gea_body_fn_decl_f16_111(const gea::Ref<gea_class_decl_f16_55>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5) {
long long b0;
long long b1;
long long b2;
b0 = gea_arg_0;
b1 = gea_arg_3;
b2 = (gea_this->count);
if (!(((b2)) >= 256LL)) goto block3;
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
void gea_body_fn_decl_f16_223(const gea::Ref<gea_class_decl_f16_55>& gea_this) {

gea_this->count = (0);
return;
}
bool gea_body_fn_decl_f2_736(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, long long gea_arg_3, double gea_arg_4, double gea_arg_5) {
bool v0;
long long b0;
double b1;
double b2;
bool v19;
b0 = gea_arg_3;
b1 = (gea::remainder(((gea::remainder((gea_arg_4), (gea_arg_5))) + (gea_arg_5)), (gea_arg_5)));
b2 = (gea::remainder(((b1) + (1)), (gea_arg_5)));
v19 = ((gea_arg_0->elementAt(((b0) + (b1))))) != 0LL;
if (!(v19)) goto block2;
v0 = (((gea_arg_0->elementAt(((b0) + (b2))))) != 0LL);
goto block3;
block2:
v0 = v19;
block3:
{
bool v1;
if (!(v0)) goto block5;
v1 = (((gea_arg_1->elementAt(((b0) + (b1))))) != 0LL);
goto block6;
block5:
v1 = v0;
block6:
{
bool v2;
if (!(v1)) goto block8;
v2 = (((gea_arg_2->elementAt(((b0) + (b1))))) <= 1LL);
goto block9;
block8:
v2 = v1;
block9:
{
bool v3;
if (!(v2)) goto block11;
v3 = (((gea_arg_2->elementAt(((b0) + (b2))))) <= 1LL);
goto block12;
block11:
v3 = v2;
block12:
return v3;
}
}
}
}
double gea_body_fn_decl_f3_1784(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {
double v0;
if (!((gea_this->hostSyncActive) != (0))) goto block2;
v0 = (gea_this->effectiveBpm);
goto block3;
block2:
v0 = (gea_this->internalBpm);
block3:
return v0;
}
void gea_body_fn_decl_f3_2369(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {
double b1;
long long b0;
double v2;
double v3;
double v4;
double v5;
double v6;
b1 = (gea::float64Product((gea_arg_0) * (128)));
b0 = (0);
v2 = b1;
v3 = b1;
v4 = b1;
v5 = b1;
v6 = b1;
block1:
if (!(((b0)) < 128LL)) goto block5;
gea_this->undoEnabled->setElement((v2 + (b0)), (gea_this->stepEnabled->elementIntegerAtIndex((b0))));
gea_this->undoTie->setElement((v3 + (b0)), (gea_this->stepTie->elementIntegerAtIndex((b0))));
gea_this->undoRatchet->setElement((v4 + (b0)), (gea_this->stepRatchet->elementIntegerAtIndex((b0))));
gea_this->undoLevel->setElement((v5 + (b0)), (gea_this->stepLevel->elementAtIndex((b0))));
gea_this->undoGate->setElement((v6 + (b0)), (gea_this->stepGateOverride->elementAtIndex((b0))));
b0 = ((b0) + 1);
goto block1;
block5:
return;
}
bool gea_body_fn_decl_f3_2758(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return ((gea_this->undoDepth) > (0));
}
bool gea_body_fn_decl_f3_2770(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return ((gea_this->redoDepth) > (0));
}
double gea_body_fn_decl_f3_2782(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return (gea_this->undoDepth);
}
double gea_body_fn_decl_f3_2791(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return (gea_this->redoDepth);
}
void gea_body_fn_decl_f3_3054(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {

if (!((gea_arg_0) >= (0))) goto block3;
gea_this->uiTimeMs = (gea_arg_0);
block3:
return;
}
double gea_body_fn_decl_f3_3831(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {

return (gea_this->activeLength);
}
long long gea_body_fn_decl_f3_3921(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {
long long v0;
if (!((gea_this->gridPage) == (1))) goto block2;
v0 = (16);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f3_3938(const gea::Ref<gea_class_decl_f3_1320>& gea_this) {
double v0;
if (!((gea_this->stereoMode) == (3))) goto block2;
v0 = (gea_this->editingChannel);
goto block3;
block2:
v0 = (0);
block3:
return v0;
}
double gea_body_fn_decl_f3_4731(const gea::Ref<gea_class_decl_f3_1320>& gea_this, double gea_arg_0) {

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
if (!((gea_arg_0) == (4))) goto block15;
return (gea_this->attackNorm);
block15:
if (!((gea_arg_0) == (5))) goto block18;
return (gea_this->releaseNorm);
block18:
if (!((gea_arg_0) == (6))) goto block21;
return (gea_this->outputNorm);
block21:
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
void gea_body_fn_decl_f4_1513(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, long long gea_arg_6) {
long long b3;
long long b4;
long long b0;
long long v0;
long long v1;
uint8_t* gea_dense_0;
std::size_t gea_dense_extent_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
uint8_t* gea_dense_2;
std::size_t gea_dense_extent_2;
double* gea_dense_3;
std::size_t gea_dense_extent_3;
double* gea_dense_4;
std::size_t gea_dense_extent_4;
bool gea_dense_ok_0;
long long b1;
long long b2;
b3 = gea_arg_5;
b4 = gea_arg_6;
b0 = (0);
v0 = b3;
v1 = b4;
gea_dense_extent_0 = gea_arg_0->size();
gea_dense_0 = gea_dense_extent_0 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_extent_1 = gea_arg_1->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_extent_2 = gea_arg_2->size();
gea_dense_2 = gea_dense_extent_2 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_extent_3 = gea_arg_3->size();
gea_dense_3 = gea_dense_extent_3 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_extent_4 = gea_arg_4->size();
gea_dense_4 = gea_dense_extent_4 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_0 = true;
block1:
if (!(((b0)) < 32LL)) goto block5;
b1 = (v0 + (b0));
b2 = (v1 + (b0));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_0)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b1)))))); else gea_arg_0->setElementIntegerAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b1))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_1) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_1->elementIntegerAtIndex((b1)))))); else gea_arg_1->setElementIntegerAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_1) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_1->elementIntegerAtIndex((b1))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_2)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_2) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b1)))))); else gea_arg_2->setElementIntegerAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_2) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b1))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_3)) gea::TypedArray<double>::writeInBounds(gea_dense_3, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_3) ? gea_dense_3[static_cast<std::size_t>((b1))] : gea_arg_3->elementAtIndex((b1))))); else gea_arg_3->setElementAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_3) ? gea_dense_3[static_cast<std::size_t>((b1))] : gea_arg_3->elementAtIndex((b1)))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_4)) gea::TypedArray<double>::writeInBounds(gea_dense_4, static_cast<std::size_t>((b2)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_4) ? gea_dense_4[static_cast<std::size_t>((b1))] : gea_arg_4->elementAtIndex((b1))))); else gea_arg_4->setElementAtIndex((b2), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_4) ? gea_dense_4[static_cast<std::size_t>((b1))] : gea_arg_4->elementAtIndex((b1)))));
b0 = ((b0) + 1);
goto block1;
block5:
return;
}
void gea_body_fn_decl_f4_1617(const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_0, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_1, const gea::Ref<gea::TypedArray<uint8_t>>& gea_arg_2, const gea::Ref<gea::TypedArray<double>>& gea_arg_3, const gea::Ref<gea::TypedArray<double>>& gea_arg_4, long long gea_arg_5, long long gea_arg_6) {
long long b8;
long long b9;
long long b0;
long long v0;
long long v1;
uint8_t* gea_dense_0;
std::size_t gea_dense_extent_0;
uint8_t* gea_dense_1;
std::size_t gea_dense_extent_1;
uint8_t* gea_dense_2;
std::size_t gea_dense_extent_2;
double* gea_dense_3;
std::size_t gea_dense_extent_3;
double* gea_dense_4;
std::size_t gea_dense_extent_4;
bool gea_dense_ok_0;
long long b1;
long long b2;
long long b3;
long long b4;
long long b5;
double b6;
double b7;
b8 = gea_arg_5;
b9 = gea_arg_6;
b0 = (0);
v0 = b8;
v1 = b9;
gea_dense_extent_0 = gea_arg_0->size();
gea_dense_0 = gea_dense_extent_0 > 0 ? gea_arg_0->data() : nullptr;
gea_dense_extent_1 = gea_arg_1->size();
gea_dense_1 = gea_dense_extent_1 > 0 ? gea_arg_1->data() : nullptr;
gea_dense_extent_2 = gea_arg_2->size();
gea_dense_2 = gea_dense_extent_2 > 0 ? gea_arg_2->data() : nullptr;
gea_dense_extent_3 = gea_arg_3->size();
gea_dense_3 = gea_dense_extent_3 > 0 ? gea_arg_3->data() : nullptr;
gea_dense_extent_4 = gea_arg_4->size();
gea_dense_4 = gea_dense_extent_4 > 0 ? gea_arg_4->data() : nullptr;
gea_dense_ok_0 = true;
block1:
if (!(((b0)) < 32LL)) goto block5;
b1 = (v0 + (b0));
b2 = (v1 + (b0));
b3 = ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b1)))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_0)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b2))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b2)))))); else gea_arg_0->setElementIntegerAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_0) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b2))) : static_cast<long long>(gea_arg_0->elementIntegerAtIndex((b2))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_0)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_0, static_cast<std::size_t>((b2)), (b3)); else gea_arg_0->setElementIntegerAtIndex((b2), (b3));
b4 = ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_1) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_1->elementIntegerAtIndex((b1)))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_1) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b2))) : static_cast<long long>(gea_arg_1->elementIntegerAtIndex((b2)))))); else gea_arg_1->setElementIntegerAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_1) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b2))) : static_cast<long long>(gea_arg_1->elementIntegerAtIndex((b2))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_1)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_1, static_cast<std::size_t>((b2)), (b4)); else gea_arg_1->setElementIntegerAtIndex((b2), (b4));
b5 = ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_2) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b1))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b1)))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_2)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_2) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b2))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b2)))))); else gea_arg_2->setElementIntegerAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_2) ? gea::TypedArray<uint8_t>::readIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b2))) : static_cast<long long>(gea_arg_2->elementIntegerAtIndex((b2))))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_2)) gea::TypedArray<uint8_t>::writeIntegerInBounds(gea_dense_2, static_cast<std::size_t>((b2)), (b5)); else gea_arg_2->setElementIntegerAtIndex((b2), (b5));
b6 = ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_3) ? gea_dense_3[static_cast<std::size_t>((b1))] : gea_arg_3->elementAtIndex((b1))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_3)) gea::TypedArray<double>::writeInBounds(gea_dense_3, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_3) ? gea_dense_3[static_cast<std::size_t>((b2))] : gea_arg_3->elementAtIndex((b2))))); else gea_arg_3->setElementAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_3) ? gea_dense_3[static_cast<std::size_t>((b2))] : gea_arg_3->elementAtIndex((b2)))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_3)) gea::TypedArray<double>::writeInBounds(gea_dense_3, static_cast<std::size_t>((b2)), (b6)); else gea_arg_3->setElementAtIndex((b2), (b6));
b7 = ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_4) ? gea_dense_4[static_cast<std::size_t>((b1))] : gea_arg_4->elementAtIndex((b1))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b1)) < gea_dense_extent_4)) gea::TypedArray<double>::writeInBounds(gea_dense_4, static_cast<std::size_t>((b1)), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_4) ? gea_dense_4[static_cast<std::size_t>((b2))] : gea_arg_4->elementAtIndex((b2))))); else gea_arg_4->setElementAtIndex((b1), ((GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_4) ? gea_dense_4[static_cast<std::size_t>((b2))] : gea_arg_4->elementAtIndex((b2)))));
if (GEA_LIKELY(gea_dense_ok_0 && static_cast<std::size_t>((b2)) < gea_dense_extent_4)) gea::TypedArray<double>::writeInBounds(gea_dense_4, static_cast<std::size_t>((b2)), (b7)); else gea_arg_4->setElementAtIndex((b2), (b7));
b0 = ((b0) + 1);
goto block1;
block5:
return;
}
void gea_body_fn_decl_f11_273(const gea::Ref<gea_class_decl_f11_115>& gea_this) {

gea_this->count = (0);
gea_this->textArenaUsed = (0);
gea_this->polyUsed = (0);
gea_this->overflowCount = (0);
gea_this->textOverflowCount = (0);
gea_this->polyOverflowCount = (0);
return;
}
void gea_body_fn_decl_f11_320(const gea::Ref<gea_class_decl_f11_115>& gea_this, long long gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, double gea_arg_5, double gea_arg_6, long long gea_arg_7, double gea_arg_8, long long gea_arg_9, double gea_arg_10, long long gea_arg_11) {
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
gea_this->overflowCount = ((gea_this->overflowCount) + (1));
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
double gea_body_fn_decl_f11_920(const gea::Ref<gea_class_decl_f11_115>& gea_this) {

return (gea_this->polyUsed);
}
void gea_body_fn_decl_f11_929(const gea::Ref<gea_class_decl_f11_115>& gea_this, double gea_arg_0, double gea_arg_1) {
double b0;
b0 = (gea_this->polyUsed);
if (!((b0) >= (4096))) goto block3;
gea_this->polyOverflowCount = ((gea_this->polyOverflowCount) + (1));
return;
block3:
gea_this->polyX->setElement((b0), (gea_arg_0));
gea_this->polyY->setElement((b0), (gea_arg_1));
gea_this->polyUsed = ((b0) + (1));
return;
}
[[maybe_unused]] void gea_body_region_node_f12_SourceFile_0_module_body() {
double v1;
double v3;
gea_global_decl_f12_59 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, std::string, bool, bool, bool, gea::Optional<bool>, gea::Optional<bool>)>{&gea_body_fn_decl_f12_59_thunk, nullptr});
v1 = gea::host::Math::PI;
gea_global_decl_f12_40 = (gea::float64Product((0.75) * v1));
v3 = gea::host::Math::PI;
gea_global_decl_f12_51 = (gea::float64Product((1.5) * v3));
return;
}
gea::Ref<gea_class_decl_f3_1320> gea_body_fn_decl_f20_118(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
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
return (((void)((nullptr)), gea::Ref<gea_class_decl_f3_1320>{}));
}
gea::Ref<gea_class_decl_f11_115> gea_body_fn_decl_f20_157(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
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
return (((void)((nullptr)), gea::Ref<gea_class_decl_f11_115>{}));
}
long long gea_body_fn_decl_f20_248(const gea::Ref<gea_class_decl_f20_49>& gea_this, double gea_arg_0) {
long long b0;
b0 = (gea::bitwiseOr((gea_arg_0), (0)));
if (((b0)) < 0LL) goto block4;
{
bool v0;
v0 = (((b0)) >= 32LL);
if (v0) goto block4;
gea_this->states->setElementAtIndex((b0), (((void)((nullptr)), gea::Ref<gea_class_decl_f3_1320>{})));
gea_this->buffers->setElementAtIndex((b0), (((void)((nullptr)), gea::Ref<gea_class_decl_f11_115>{})));
return (1);
}
block4:
return (0);
}
double gea_body_fn_decl_f7_16(double gea_arg_0) {

if (!((gea_arg_0) < (0))) goto block3;
return (0);
block3:
if (!((gea_arg_0) > (1))) goto block6;
return (1);
block6:
return (gea_arg_0);
}
double gea_body_fn_decl_f7_40(double gea_arg_0, double gea_arg_1, double gea_arg_2) {

if (!((gea_arg_0) < (gea_arg_1))) goto block3;
return (gea_arg_1);
block3:
if (!((gea_arg_0) > (gea_arg_2))) goto block6;
return (gea_arg_2);
block6:
return (gea_arg_0);
}
bool gea_body_fn_decl_f7_70(double gea_arg_0, double gea_arg_1, double gea_arg_2, double gea_arg_3, double gea_arg_4, long long gea_arg_5) {
bool v0;
long long b0;
bool v5;
b0 = gea_arg_5;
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
v1 = ((gea_arg_1) >= (gea_arg_3));
goto block6;
block5:
v1 = v0;
block6:
{
bool v2;
if (!(v1)) goto block8;
v2 = ((gea_arg_1) <= ((gea_arg_3) + (b0)));
goto block9;
block8:
v2 = v1;
block9:
return v2;
}
}
}
bool gea_body_fn_decl_f7_122(double gea_arg_0, double gea_arg_1, long long gea_arg_2, long long gea_arg_3, long long gea_arg_4) {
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
[[maybe_unused]] void gea_body_region_node_f16_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f16_55>()> v0;
gea_global_decl_f16_10 = (1);
gea_global_decl_f16_16 = (2);
gea_global_decl_f16_22 = (3);
gea_global_decl_f16_28 = (4);
gea_global_decl_f16_34 = (5);
gea_global_decl_f16_40 = (6);
gea_global_decl_f16_46 = (7);
gea_global_decl_f16_52 = (256);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f16_55>()>{&gea_construct_decl_f16_55_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f16_55>()};
gea_global_decl_f16_55 = std::move(v0);
return;
}
double gea_body_fn_decl_f2_49(double gea_arg_0) {
long long b0;
b0 = (gea::bitwiseOr((gea_arg_0), (0)));
if (!(((b0)) == 0LL)) goto block3;
return (4);
block3:
if (!(((b0)) == 1LL)) goto block6;
return (2);
block6:
if (!(((b0)) == 2LL)) goto block9;
return (1);
block9:
if (!(((b0)) == 3LL)) goto block12;
return (0.5);
block12:
if (!(((b0)) == 4LL)) goto block15;
return (0.25);
block15:
if (!(((b0)) == 5LL)) goto block18;
return (0.125);
block18:
if (!(((b0)) == 6LL)) goto block21;
return (0.0625);
block21:
if (!(((b0)) == 7LL)) goto block24;
return (gea::float64Product((1) * (static_cast<double>((2)) / static_cast<double>((3)))));
block24:
if (!(((b0)) == 8LL)) goto block27;
return (gea::float64Product((0.5) * (static_cast<double>((2)) / static_cast<double>((3)))));
block27:
if (!(((b0)) == 9LL)) goto block30;
return (gea::float64Product((0.25) * (static_cast<double>((2)) / static_cast<double>((3)))));
block30:
if (!(((b0)) == 10LL)) goto block33;
return (gea::float64Product((0.125) * (static_cast<double>((2)) / static_cast<double>((3)))));
block33:
if (!(((b0)) == 11LL)) goto block36;
return (1.5);
block36:
if (!(((b0)) == 12LL)) goto block39;
return (0.75);
block39:
if (!(((b0)) == 13LL)) goto block42;
return (0.375);
block42:
return (0.25);
}
[[maybe_unused]] void gea_body_region_node_f19_SourceFile_0_module_body() {

[&]() __attribute__((noinline)) -> void {
gea_global_decl_f19_1656 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f19_1656_thunk, nullptr});
gea_global_decl_f19_1708 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f19_1708_thunk, nullptr});
gea_global_decl_f19_1760 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f19_1760_thunk, nullptr});
gea_global_decl_f19_1778 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f19_1778_thunk, nullptr});
gea_global_decl_f19_1816 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f19_1816_thunk, nullptr});
gea_global_decl_f19_1847 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f19_1847_thunk, nullptr});
gea_global_decl_f19_1926 = (gea::CallableObject<double()>{&gea_body_fn_decl_f19_1926_thunk, nullptr});
gea_global_decl_f19_9 = (1080);
gea_global_decl_f19_15 = (620);
gea_global_decl_f19_45 = (16);
gea_global_decl_f19_57 = (64);
gea_global_decl_f19_63 = (286);
gea_global_decl_f19_69 = (16);
gea_global_decl_f19_75 = (28);
gea_global_decl_f19_81 = (32);
gea_global_decl_f19_87 = (318);
gea_global_decl_f19_93 = (16);
gea_global_decl_f19_99 = (236);
gea_global_decl_f19_105 = (32);
gea_global_decl_f19_111 = (558);
gea_global_decl_f19_117 = (16);
gea_global_decl_f19_123 = (28);
gea_global_decl_f19_129 = (32);
gea_global_decl_f19_135 = (590);
gea_global_decl_f19_141 = (16);
gea_global_decl_f19_147 = (42);
gea_global_decl_f19_153 = (32);
gea_global_decl_f19_159 = (648);
gea_global_decl_f19_165 = (16);
gea_global_decl_f19_171 = (144);
gea_global_decl_f19_177 = (32);
gea_global_decl_f19_183 = (648);
gea_global_decl_f19_189 = (16);
gea_global_decl_f19_195 = (72);
gea_global_decl_f19_201 = (32);
gea_global_decl_f19_207 = (720);
gea_global_decl_f19_213 = (16);
gea_global_decl_f19_219 = (72);
gea_global_decl_f19_225 = (32);
gea_global_decl_f19_231 = (808);
gea_global_decl_f19_237 = (16);
gea_global_decl_f19_243 = (44);
gea_global_decl_f19_249 = (32);
gea_global_decl_f19_255 = (856);
gea_global_decl_f19_261 = (16);
gea_global_decl_f19_267 = (44);
gea_global_decl_f19_273 = (32);
gea_global_decl_f19_279 = (910);
gea_global_decl_f19_285 = (16);
gea_global_decl_f19_291 = (96);
gea_global_decl_f19_297 = (32);
gea_global_decl_f19_303 = (1014);
gea_global_decl_f19_309 = (16);
gea_global_decl_f19_315 = (50);
gea_global_decl_f19_321 = (32);
gea_global_decl_f19_327 = (74);
gea_global_decl_f19_333 = (184);
gea_global_decl_f19_339 = (16);
gea_global_decl_f19_345 = (74);
gea_global_decl_f19_351 = (254);
gea_global_decl_f19_357 = (184);
gea_global_decl_f19_363 = (28);
gea_global_decl_f19_369 = (104);
gea_global_decl_f19_375 = (136);
}();
[&]() __attribute__((noinline)) -> void {
gea_global_decl_f19_381 = (44);
gea_global_decl_f19_387 = (172);
gea_global_decl_f19_393 = (104);
gea_global_decl_f19_399 = (86);
gea_global_decl_f19_405 = (20);
gea_global_decl_f19_411 = (172);
gea_global_decl_f19_417 = (128);
gea_global_decl_f19_423 = (86);
gea_global_decl_f19_429 = (20);
gea_global_decl_f19_435 = (28);
gea_global_decl_f19_441 = (162);
gea_global_decl_f19_447 = (28);
gea_global_decl_f19_453 = (42);
gea_global_decl_f19_459 = (60);
gea_global_decl_f19_465 = (162);
gea_global_decl_f19_471 = (166);
gea_global_decl_f19_477 = (42);
gea_global_decl_f19_483 = (230);
gea_global_decl_f19_489 = (162);
gea_global_decl_f19_495 = (28);
gea_global_decl_f19_501 = (42);
gea_global_decl_f19_507 = (280);
gea_global_decl_f19_513 = (74);
gea_global_decl_f19_519 = (258);
gea_global_decl_f19_525 = (184);
gea_global_decl_f19_531 = (548);
gea_global_decl_f19_537 = (74);
gea_global_decl_f19_543 = (264);
gea_global_decl_f19_549 = (184);
gea_global_decl_f19_555 = (560);
gea_global_decl_f19_561 = (222);
gea_global_decl_f19_567 = (240);
gea_global_decl_f19_573 = (24);
gea_global_decl_f19_579 = (60);
gea_global_decl_f19_585 = (822);
gea_global_decl_f19_591 = (74);
gea_global_decl_f19_597 = (242);
gea_global_decl_f19_603 = (184);
gea_global_decl_f19_609 = (934);
gea_global_decl_f19_615 = (120);
gea_global_decl_f19_621 = (30);
gea_global_decl_f19_627 = (26);
gea_global_decl_f19_633 = (968);
gea_global_decl_f19_639 = (120);
gea_global_decl_f19_645 = (50);
gea_global_decl_f19_651 = (26);
gea_global_decl_f19_657 = (1022);
gea_global_decl_f19_663 = (120);
gea_global_decl_f19_669 = (30);
gea_global_decl_f19_675 = (26);
gea_global_decl_f19_681 = (934);
gea_global_decl_f19_687 = (174);
gea_global_decl_f19_693 = (30);
gea_global_decl_f19_699 = (26);
gea_global_decl_f19_705 = (968);
gea_global_decl_f19_711 = (174);
gea_global_decl_f19_717 = (50);
gea_global_decl_f19_723 = (26);
gea_global_decl_f19_729 = (1022);
gea_global_decl_f19_735 = (174);
gea_global_decl_f19_741 = (30);
gea_global_decl_f19_747 = (26);
gea_global_decl_f19_753 = (834);
gea_global_decl_f19_759 = (222);
}();
[&]() __attribute__((noinline)) -> void {
gea_global_decl_f19_765 = (218);
gea_global_decl_f19_771 = (24);
gea_global_decl_f19_777 = (54.5);
gea_global_decl_f19_783 = (7);
gea_global_decl_f19_789 = (36);
gea_global_decl_f19_795 = (26);
gea_global_decl_f19_801 = (338);
gea_global_decl_f19_807 = (160);
gea_global_decl_f19_813 = (424);
gea_global_decl_f19_819 = (160);
gea_global_decl_f19_825 = (500);
gea_global_decl_f19_831 = (164);
gea_global_decl_f19_837 = (606);
gea_global_decl_f19_843 = (154);
gea_global_decl_f19_849 = (692);
gea_global_decl_f19_855 = (158);
gea_global_decl_f19_861 = (768);
gea_global_decl_f19_867 = (158);
gea_global_decl_f19_873 = (878);
gea_global_decl_f19_879 = (154);
gea_global_decl_f19_885 = (16);
gea_global_decl_f19_891 = (268);
gea_global_decl_f19_897 = (1048);
gea_global_decl_f19_903 = (96);
gea_global_decl_f19_909 = (16);
gea_global_decl_f19_915 = (374);
gea_global_decl_f19_921 = (1048);
gea_global_decl_f19_927 = (200);
gea_global_decl_f19_933 = (296);
gea_global_decl_f19_939 = (382);
gea_global_decl_f19_945 = (116);
gea_global_decl_f19_951 = (24);
gea_global_decl_f19_957 = (296);
gea_global_decl_f19_963 = (382);
gea_global_decl_f19_969 = (58);
gea_global_decl_f19_975 = (24);
gea_global_decl_f19_981 = (354);
gea_global_decl_f19_987 = (382);
gea_global_decl_f19_993 = (58);
gea_global_decl_f19_999 = (24);
gea_global_decl_f19_1005 = (424);
gea_global_decl_f19_1011 = (382);
gea_global_decl_f19_1017 = (68);
gea_global_decl_f19_1023 = (24);
gea_global_decl_f19_1029 = (424);
gea_global_decl_f19_1035 = (382);
gea_global_decl_f19_1041 = (34);
gea_global_decl_f19_1047 = (24);
gea_global_decl_f19_1053 = (458);
gea_global_decl_f19_1059 = (382);
gea_global_decl_f19_1065 = (34);
gea_global_decl_f19_1071 = (24);
gea_global_decl_f19_1077 = (954);
gea_global_decl_f19_1083 = (382);
gea_global_decl_f19_1089 = (98);
gea_global_decl_f19_1095 = (24);
gea_global_decl_f19_1101 = (32);
gea_global_decl_f19_1107 = (414);
gea_global_decl_f19_1113 = (54);
gea_global_decl_f19_1119 = (144);
gea_global_decl_f19_1125 = (8);
gea_global_decl_f19_1131 = (8);
gea_global_decl_f19_1137 = (1008);
gea_global_decl_f19_1143 = (144);
}();
[&]() __attribute__((noinline)) -> void {
gea_global_decl_f19_1149 = (24);
gea_global_decl_f19_1155 = (116);
gea_global_decl_f19_1161 = (120);
gea_global_decl_f19_1167 = (20);
gea_global_decl_f19_1173 = (16);
gea_global_decl_f19_1179 = (582);
gea_global_decl_f19_1185 = (1048);
gea_global_decl_f19_1191 = (32);
gea_global_decl_f19_1197 = (478);
gea_global_decl_f19_1203 = (587);
gea_global_decl_f19_1209 = (204);
gea_global_decl_f19_1215 = (22);
gea_global_decl_f19_1221 = (34);
gea_global_decl_f19_1227 = (692);
gea_global_decl_f19_1233 = (587);
gea_global_decl_f19_1239 = (76);
gea_global_decl_f19_1245 = (22);
gea_global_decl_f19_1251 = (816);
gea_global_decl_f19_1257 = (589);
gea_global_decl_f19_1275 = (286);
gea_global_decl_f19_1281 = (54);
gea_global_decl_f19_1287 = (336);
gea_global_decl_f19_1293 = (256);
gea_global_decl_f19_1305 = (8);
gea_global_decl_f19_1311 = (160);
gea_global_decl_f19_1317 = (28);
gea_global_decl_f19_1323 = (720);
gea_global_decl_f19_1329 = (412);
gea_global_decl_f19_1335 = (332);
gea_global_decl_f19_1341 = (152);
gea_global_decl_f19_1347 = (252);
gea_global_decl_f19_1353 = (188);
gea_global_decl_f19_1359 = (320);
gea_global_decl_f19_1365 = (166);
gea_global_decl_f19_1371 = (440);
gea_global_decl_f19_1377 = (276);
gea_global_decl_f19_1383 = (0);
gea_global_decl_f19_1389 = (1);
gea_global_decl_f19_1395 = (2);
gea_global_decl_f19_1401 = (3);
gea_global_decl_f19_1407 = (4);
gea_global_decl_f19_1413 = (5);
gea_global_decl_f19_1419 = (6);
gea_global_decl_f19_1425 = (7);
gea_global_decl_f19_1431 = (8);
gea_global_decl_f19_1437 = (9);
gea_global_decl_f19_1443 = (10);
gea_global_decl_f19_1449 = (11);
gea_global_decl_f19_1455 = (12);
gea_global_decl_f19_1461 = (13);
gea_global_decl_f19_1467 = (14);
gea_global_decl_f19_1473 = (15);
gea_global_decl_f19_1479 = (16);
gea_global_decl_f19_1485 = (17);
gea_global_decl_f19_1491 = (18);
gea_global_decl_f19_1497 = (19);
gea_global_decl_f19_1503 = (20);
gea_global_decl_f19_1509 = (21);
gea_global_decl_f19_1515 = (22);
gea_global_decl_f19_1521 = (23);
gea_global_decl_f19_1527 = (24);
gea_global_decl_f19_1533 = (25);
gea_global_decl_f19_1539 = (26);
gea_global_decl_f19_1545 = (40);
}();
gea_global_decl_f19_1551 = (50);
gea_global_decl_f19_1557 = (60);
gea_global_decl_f19_1563 = (100);
gea_global_decl_f19_1569 = (200);
gea_global_decl_f19_1575 = (300);
gea_global_decl_f19_1581 = (400);
gea_global_decl_f19_1587 = (500);
gea_global_decl_f19_1593 = (530);
gea_global_decl_f19_1599 = (560);
gea_global_decl_f19_1605 = (561);
gea_global_decl_f19_1611 = (562);
gea_global_decl_f19_1617 = (563);
gea_global_decl_f19_1623 = (564);
gea_global_decl_f19_1629 = (565);
gea_global_decl_f19_1635 = (566);
gea_global_decl_f19_1641 = (570);
gea_global_decl_f19_1647 = (580);
gea_global_decl_f19_1653 = (590);
return;
}
long long gea_body_fn_decl_f19_1656(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return (338);
block3:
if (!(((b0)) == 1LL)) goto block6;
return (606);
block6:
if (!(((b0)) == 2LL)) goto block9;
return (424);
block9:
if (!(((b0)) == 3LL)) goto block12;
return (878);
block12:
if (!(((b0)) == 4LL)) goto block15;
return (692);
block15:
if (!(((b0)) == 5LL)) goto block18;
return (768);
block18:
return (500);
}
long long gea_body_fn_decl_f19_1708(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return (160);
block3:
if (!(((b0)) == 1LL)) goto block6;
return (154);
block6:
if (!(((b0)) == 2LL)) goto block9;
return (160);
block9:
if (!(((b0)) == 3LL)) goto block12;
return (154);
block12:
if (!(((b0)) == 4LL)) goto block15;
return (158);
block15:
if (!(((b0)) == 5LL)) goto block18;
return (158);
block18:
return (164);
}
long long gea_body_fn_decl_f19_1760(long long gea_arg_0) {
long long v0;
long long b0;
b0 = gea_arg_0;
if (!(((b0)) < 4LL)) goto block2;
v0 = (36);
goto block3;
block2:
v0 = (26);
block3:
return v0;
}
long long gea_body_fn_decl_f19_1816(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((gea::integerRemainder((b0), (4)))) == 3LL)) goto block6;
{
bool v0;
v0 = (((b0)) < 15LL);
if (!(v0)) goto block6;
return (static_cast<long long>((8)) + (8));
}
block6:
return (8);
}
std::string gea_body_fn_decl_f3_689(double gea_arg_0) {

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
std::string gea_body_fn_decl_f3_797(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return ("A");
block3:
if (!(((b0)) == 1LL)) goto block6;
return ("B");
block6:
if (!(((b0)) == 2LL)) goto block9;
return ("AB");
block9:
if (!(((b0)) == 3LL)) goto block12;
return ("AABB");
block12:
if (!(((b0)) == 4LL)) goto block15;
return ("AAAB");
block15:
if (!(((b0)) == 5LL)) goto block18;
return ("ABBA");
block18:
return ("A");
}
std::string gea_body_fn_decl_f3_849(double gea_arg_0) {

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
std::string gea_body_fn_decl_f3_887(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return ("LIN");
block3:
if (!(((b0)) == 1LL)) goto block6;
return ("SMTH");
block6:
if (!(((b0)) == 2LL)) goto block9;
return ("EXP");
block9:
if (!(((b0)) == 3LL)) goto block12;
return ("OPT");
block12:
return ("SMTH");
}
std::string gea_body_fn_decl_f3_925(double gea_arg_0) {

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
std::string gea_body_fn_decl_f3_963(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return ("LINK");
block3:
if (!(((b0)) == 1LL)) goto block6;
return ("OFFS");
block6:
if (!(((b0)) == 2LL)) goto block9;
return ("INV");
block9:
if (!(((b0)) == 3LL)) goto block12;
return ("L/R");
block12:
return ("LINK");
}
std::string gea_body_fn_decl_f3_1001(double gea_arg_0) {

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
long long gea_body_fn_decl_f3_1905(const gea::Ref<gea_class_decl_f3_1320>& , double gea_arg_0, double gea_arg_1) {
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
std::string gea_body_fn_decl_f3_5301(const gea::Ref<gea_class_decl_f3_1320>& , double gea_arg_0) {

if (!((gea_arg_0) == (0))) goto block3;
return ("DEPTH");
block3:
if (!((gea_arg_0) == (1))) goto block6;
return ("GATE");
block6:
if (!((gea_arg_0) == (2))) goto block9;
return ("MIX");
block9:
if (!((gea_arg_0) == (3))) goto block12;
return ("SWING");
block12:
if (!((gea_arg_0) == (4))) goto block15;
return ("ATTACK");
block15:
if (!((gea_arg_0) == (5))) goto block18;
return ("RELEASE");
block18:
if (!((gea_arg_0) == (6))) goto block21;
return ("OUTPUT");
block21:
return ("PARAM");
}
[[maybe_unused]] void gea_body_region_node_f10_SourceFile_0_module_body() {

gea_global_decl_f10_31 = (gea::CallableObject<bool(double, double)>{&gea_body_fn_decl_f10_31_thunk, nullptr});
gea_global_decl_f10_51 = (gea::CallableObject<double(double, double, bool)>{&gea_body_fn_decl_f10_51_thunk, nullptr});
gea_global_decl_f10_10 = (1);
gea_global_decl_f10_16 = (2);
gea_global_decl_f10_22 = (4);
gea_global_decl_f10_28 = (8);
return;
}
bool gea_body_fn_decl_f10_31(double gea_arg_0, long long gea_arg_1) {
long long b0;
b0 = gea_arg_1;
return (((gea::bitwiseAnd((gea_arg_0), (b0)))) != 0LL);
}
double gea_body_fn_decl_f10_51(double gea_arg_0, long long gea_arg_1, bool gea_arg_2) {
long long v0;
long long b0;
b0 = gea_arg_1;
if (!(gea_arg_2)) goto block2;
v0 = ((b0) * (4));
goto block3;
block2:
v0 = (b0);
block3:
{
double v1;
long long b1;
b1 = v0;
if (!(((b1)) > 0LL)) goto block5;
v1 = ((gea_arg_0) / (b1));
goto block6;
block5:
v1 = (0);
block6:
return v1;
}
}
[[maybe_unused]] void gea_body_region_node_f1_SourceFile_0_module_body() {

gea_global_decl_f1_37 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f1_37_thunk, nullptr});
gea_global_decl_f1_72 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<int32_t>>, double, double)>{&gea_body_fn_decl_f1_72_thunk, nullptr});
gea_global_decl_f1_129 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)>{&gea_body_fn_decl_f1_129_thunk, nullptr});
gea_global_decl_f1_437 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double, double, gea::Ref<gea::TypedArray<int32_t>>)>{&gea_body_fn_decl_f1_437_thunk, nullptr});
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
[[maybe_unused]] void gea_body_region_node_f4_SourceFile_0_module_body() {

gea_global_decl_f4_93 = (gea::CallableObject<std::string(double)>{&gea_body_fn_decl_f4_93_thunk, nullptr});
gea_global_decl_f4_187 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f4_187_thunk, nullptr});
gea_global_decl_f4_224 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)>{&gea_body_fn_decl_f4_224_thunk, nullptr});
gea_global_decl_f4_318 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)>{&gea_body_fn_decl_f4_318_thunk, nullptr});
gea_global_decl_f4_424 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)>{&gea_body_fn_decl_f4_424_thunk, nullptr});
gea_global_decl_f4_516 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double)>{&gea_body_fn_decl_f4_516_thunk, nullptr});
gea_global_decl_f4_775 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)>{&gea_body_fn_decl_f4_775_thunk, nullptr});
gea_global_decl_f4_1003 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double)>{&gea_body_fn_decl_f4_1003_thunk, nullptr});
gea_global_decl_f4_1212 = (gea::CallableObject<double(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double, double)>{&gea_body_fn_decl_f4_1212_thunk, nullptr});
gea_global_decl_f4_1513 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)>{&gea_body_fn_decl_f4_1513_thunk, nullptr});
gea_global_decl_f4_1617 = (gea::CallableObject<void(gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<uint8_t>>, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, double)>{&gea_body_fn_decl_f4_1617_thunk, nullptr});
gea_global_decl_f4_18 = (0);
gea_global_decl_f4_24 = (1);
gea_global_decl_f4_30 = (2);
gea_global_decl_f4_36 = (3);
gea_global_decl_f4_42 = (4);
gea_global_decl_f4_48 = (5);
gea_global_decl_f4_54 = (6);
gea_global_decl_f4_60 = (7);
gea_global_decl_f4_66 = (8);
gea_global_decl_f4_72 = (9);
gea_global_decl_f4_78 = (10);
gea_global_decl_f4_84 = (11);
gea_global_decl_f4_90 = (12);
return;
}
std::string gea_body_fn_decl_f4_93(long long gea_arg_0) {
long long b0;
b0 = gea_arg_0;
if (!(((b0)) == 0LL)) goto block3;
return ("CLEAR");
block3:
if (!(((b0)) == 1LL)) goto block6;
return ("FILL");
block6:
if (!(((b0)) == 2LL)) goto block9;
return ("INVERT");
block9:
if (!(((b0)) == 3LL)) goto block12;
return ("SHIFT <");
block12:
if (!(((b0)) == 4LL)) goto block15;
return ("SHIFT >");
block15:
if (!(((b0)) == 5LL)) goto block18;
return ("REVERSE");
block18:
if (!(((b0)) == 6LL)) goto block21;
return ("COPY A>B");
block21:
if (!(((b0)) == 7LL)) goto block24;
return ("COPY B>A");
block24:
if (!(((b0)) == 8LL)) goto block27;
return ("SWAP A/B");
block27:
if (!(((b0)) == 9LL)) goto block30;
return ("RANDOM");
block30:
if (!(((b0)) == 10LL)) goto block33;
return ("EUCLID 5");
block33:
if (!(((b0)) == 11LL)) goto block36;
return ("EUCLID 7");
block36:
return ("TOOL");
}
[[maybe_unused]] void gea_body_region_node_f18_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f18_646>()> v1;
gea_global_decl_f18_588 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f18_588_thunk, nullptr});
gea_global_decl_f18_585 = (100);
v1 = gea::ConstructorObject<gea::Ref<gea_class_decl_f18_646>()>{&gea_construct_decl_f18_646_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f18_646>()};
gea_global_decl_f18_646 = std::move(v1);
return;
}
long long gea_body_fn_decl_f18_588(double gea_arg_0) {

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
if (!((gea_arg_0) == (4))) goto block15;
return (106);
block15:
if (!((gea_arg_0) == (5))) goto block18;
return (107);
block18:
if (!((gea_arg_0) == (6))) goto block21;
return (112);
block21:
return (108);
}
[[maybe_unused]] void gea_body_region_node_f11_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f11_115>()> v0;
gea_global_decl_f11_4 = (1);
gea_global_decl_f11_10 = (2);
gea_global_decl_f11_22 = (4);
gea_global_decl_f11_28 = (5);
gea_global_decl_f11_34 = (6);
gea_global_decl_f11_40 = (7);
gea_global_decl_f11_46 = (8);
gea_global_decl_f11_52 = (9);
gea_global_decl_f11_58 = (10);
gea_global_decl_f11_64 = (11);
gea_global_decl_f11_70 = (12);
gea_global_decl_f11_76 = (13);
gea_global_decl_f11_82 = (0);
gea_global_decl_f11_88 = (1);
gea_global_decl_f11_94 = (2);
gea_global_decl_f11_100 = (2048);
gea_global_decl_f11_106 = (16384);
gea_global_decl_f11_112 = (4096);
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f11_115>()>{&gea_construct_decl_f11_115_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f11_115>()};
gea_global_decl_f11_115 = std::move(v0);
return;
}
[[maybe_unused]] void gea_body_region_node_f14_SourceFile_0_module_body() {

gea_global_decl_f14_4 = (3907378431);
gea_global_decl_f14_10 = (4075874815);
gea_global_decl_f14_16 = (3637890303);
gea_global_decl_f14_22 = (3823097087);
gea_global_decl_f14_28 = (3402021887);
gea_global_decl_f14_34 = (2980880639);
gea_global_decl_f14_40 = (623389439);
gea_global_decl_f14_46 = (791885567);
gea_global_decl_f14_52 = (438116351);
gea_global_decl_f14_58 = (909786623);
gea_global_decl_f14_64 = (707670527);
gea_global_decl_f14_70 = (1061505535);
gea_global_decl_f14_76 = (3671576319);
gea_global_decl_f14_82 = (3317806847);
gea_global_decl_f14_88 = (623323647);
gea_global_decl_f14_94 = (1549755391);
gea_global_decl_f14_100 = (2088731391);
gea_global_decl_f14_106 = (4059031807);
gea_global_decl_f14_112 = (2762384895);
gea_global_decl_f14_118 = (4083819007);
gea_global_decl_f14_124 = (4287249919);
gea_global_decl_f14_130 = (3410957055);
gea_global_decl_f14_136 = (4083818808);
gea_global_decl_f14_148 = (975444479);
gea_global_decl_f14_154 = (4071441151);
gea_global_decl_f14_160 = (4071440944);
gea_global_decl_f14_172 = (1923642879);
gea_global_decl_f14_184 = (3596043775);
gea_global_decl_f14_190 = (991960575);
gea_global_decl_f14_196 = (303306393);
gea_global_decl_f14_202 = (269620309);
gea_global_decl_f14_208 = (7);
gea_global_decl_f14_214 = (4);
gea_global_decl_f14_220 = (5);
gea_global_decl_f14_226 = (8);
gea_global_decl_f14_232 = (25);
gea_global_decl_f14_238 = (17);
return;
}
[[maybe_unused]] void gea_body_region_node_f7_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f7_175>()> v4;
gea_global_decl_f7_16 = (gea::CallableObject<double(double)>{&gea_body_fn_decl_f7_16_thunk, nullptr});
gea_global_decl_f7_40 = (gea::CallableObject<double(double, double, double)>{&gea_body_fn_decl_f7_40_thunk, nullptr});
gea_global_decl_f7_70 = (gea::CallableObject<bool(double, double, double, double, double, double)>{&gea_body_fn_decl_f7_70_thunk, nullptr});
gea_global_decl_f7_122 = (gea::CallableObject<bool(double, double, double, double, double)>{&gea_body_fn_decl_f7_122_thunk, nullptr});
v4 = gea::ConstructorObject<gea::Ref<gea_class_decl_f7_175>()>{&gea_construct_decl_f7_175_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f7_175>()};
gea_global_decl_f7_175 = std::move(v4);
return;
}
[[maybe_unused]] void gea_body_region_node_f15_SourceFile_0_module_body() {

gea_global_decl_f15_39 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, bool, bool, bool, gea::Optional<double>, gea::Optional<double>, gea::Optional<double>, gea::Optional<bool>, gea::Optional<double>)>{&gea_body_fn_decl_f15_39_thunk, nullptr});
gea_global_decl_f15_282 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, bool, gea::Optional<double>, gea::Optional<double>)>{&gea_body_fn_decl_f15_282_thunk, nullptr});
return;
}
[[maybe_unused]] void gea_body_region_node_f13_SourceFile_0_module_body() {

gea_global_decl_f13_37 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, gea::Optional<bool>, gea::Optional<double>)>{&gea_body_fn_decl_f13_37_thunk, nullptr});
gea_global_decl_f13_99 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, bool, bool, gea::Optional<bool>, gea::Optional<double>, gea::Optional<double>, gea::Optional<bool>)>{&gea_body_fn_decl_f13_99_thunk, nullptr});
return;
}
[[maybe_unused]] void gea_body_region_node_f9_SourceFile_0_module_body() {

gea_global_decl_f9_27 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, std::string, std::string, gea::Optional<double>, gea::Optional<bool>, gea::Optional<bool>, gea::Optional<double>)>{&gea_body_fn_decl_f9_27_thunk, nullptr});
return;
}
[[maybe_unused]] void gea_body_region_node_f8_SourceFile_0_module_body() {

gea_global_decl_f8_21 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, double, gea::Optional<double>)>{&gea_body_fn_decl_f8_21_thunk, nullptr});
return;
}
[[maybe_unused]] void gea_body_region_node_f6_SourceFile_0_module_body() {

gea_global_decl_f6_39 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, gea::Ref<gea::TypedArray<double>>, gea::Ref<gea::TypedArray<double>>, double, bool, gea::Ref<gea::TypedArray<double>>, double, double, bool, std::string, std::string, bool)>{&gea_body_fn_decl_f6_39_thunk, nullptr});
return;
}
[[maybe_unused]] void gea_body_region_node_f17_SourceFile_0_module_body() {

gea_global_decl_f17_47 = (gea::CallableObject<void(gea::Ref<gea_class_decl_f11_115>, double, double, double, double, double, double, double)>{&gea_body_fn_decl_f17_47_thunk, nullptr});
return;
}
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f3_1320>>> gea_body_fn_decl_f20_52(const gea::Ref<gea_class_decl_f20_49>& ) {

return (gea::makeRef<gea::ArrayObject<gea::Ref<gea_class_decl_f3_1320>>>());
}
gea::Ref<gea::ArrayObject<gea::Ref<gea_class_decl_f11_115>>> gea_body_fn_decl_f20_63(const gea::Ref<gea_class_decl_f20_49>& ) {

return (gea::makeRef<gea::ArrayObject<gea::Ref<gea_class_decl_f11_115>>>());
}
[[maybe_unused]] void gea_body_region_node_f0_SourceFile_0_module_body() {
gea::ConstructorObject<gea::Ref<gea_class_decl_f0_669>()> v0;
v0 = gea::ConstructorObject<gea::Ref<gea_class_decl_f0_669>()>{&gea_construct_decl_f0_669_thunk, gea::allocateNativeClassMethodEnvironment<gea_class_decl_f0_669>()};
gea_global_decl_f0_669 = std::move(v0);
return;
}
long long gea_body_fn_decl_f2_1631(const gea::Ref<gea_class_decl_f2_1577>& ) {

return (-(1));
}
long long gea_body_fn_decl_f19_1926() {

return ((static_cast<long long>((414)) - (188)) - (10));
}
long long gea_body_fn_decl_f3_1451(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (-(1));
}
long long gea_body_fn_decl_f3_1482(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (-(1));
}
long long gea_body_fn_decl_f3_1566(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (-(10000));
}
long long gea_body_fn_decl_f3_1647(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (-(1));
}
long long gea_body_fn_decl_f3_1683(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (-(1));
}
long long gea_body_fn_decl_f7_178(const gea::Ref<gea_class_decl_f7_175>& ) {

return (1);
}
long long gea_body_fn_decl_f7_183(const gea::Ref<gea_class_decl_f7_175>& ) {

return (1);
}
long long gea_body_fn_decl_f7_188(const gea::Ref<gea_class_decl_f7_175>& ) {

return (0);
}
long long gea_body_fn_decl_f7_193(const gea::Ref<gea_class_decl_f7_175>& ) {

return (0);
}
long long gea_body_fn_decl_f7_198(const gea::Ref<gea_class_decl_f7_175>& ) {

return (1080);
}
long long gea_body_fn_decl_f7_203(const gea::Ref<gea_class_decl_f7_175>& ) {

return (620);
}
long long gea_body_fn_decl_f16_58(const gea::Ref<gea_class_decl_f16_55>& ) {

return (0);
}
long long gea_body_fn_decl_f2_1637(const gea::Ref<gea_class_decl_f2_1577>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1323(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1);
}
long long gea_body_fn_decl_f3_1335(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1);
}
long long gea_body_fn_decl_f3_1340(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1366(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (122);
}
long long gea_body_fn_decl_f3_1371(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (122);
}
long long gea_body_fn_decl_f3_1376(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1);
}
long long gea_body_fn_decl_f3_1381(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (4);
}
long long gea_body_fn_decl_f3_1386(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (16);
}
long long gea_body_fn_decl_f3_1391(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1);
}
long long gea_body_fn_decl_f3_1396(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1401(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1406(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1411(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1416(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1);
}
long long gea_body_fn_decl_f3_1421(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1426(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (2);
}
long long gea_body_fn_decl_f3_1431(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1436(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1441(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1446(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1457(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1462(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1467(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1472(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1477(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1488(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1493(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1498(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1503(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1548(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1561(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1572(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1369948969);
}
long long gea_body_fn_decl_f3_1632(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1637(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1642(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1653(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1658(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1663(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1668(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1673(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1678(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1689(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1694(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
double gea_body_fn_decl_f3_1699(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0.85);
}
long long gea_body_fn_decl_f3_1704(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1);
}
long long gea_body_fn_decl_f3_1709(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1722(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1727(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (0);
}
long long gea_body_fn_decl_f3_1740(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1);
}
long long gea_body_fn_decl_f3_1761(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1);
}
long long gea_body_fn_decl_f3_1766(const gea::Ref<gea_class_decl_f3_1320>& ) {

return (1);
}
long long gea_body_fn_decl_f11_118(const gea::Ref<gea_class_decl_f11_115>& ) {

return (2048);
}
long long gea_body_fn_decl_f11_123(const gea::Ref<gea_class_decl_f11_115>& ) {

return (0);
}
long long gea_body_fn_decl_f11_128(const gea::Ref<gea_class_decl_f11_115>& ) {

return (0);
}
long long gea_body_fn_decl_f11_133(const gea::Ref<gea_class_decl_f11_115>& ) {

return (0);
}
long long gea_body_fn_decl_f11_138(const gea::Ref<gea_class_decl_f11_115>& ) {

return (0);
}
long long gea_body_fn_decl_f11_247(const gea::Ref<gea_class_decl_f11_115>& ) {

return (0);
}
long long gea_body_fn_decl_f11_268(const gea::Ref<gea_class_decl_f11_115>& ) {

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
gea_body_region_node_f7_SourceFile_0_module_body();
gea_body_region_node_f16_SourceFile_0_module_body();
gea_body_region_node_f2_SourceFile_0_module_body();
gea_body_region_node_f19_SourceFile_0_module_body();
gea_body_region_node_f3_SourceFile_0_module_body();
gea_body_region_node_f10_SourceFile_0_module_body();
gea_body_region_node_f1_SourceFile_0_module_body();
gea_body_region_node_f4_SourceFile_0_module_body();
gea_body_region_node_f18_SourceFile_0_module_body();
gea_body_region_node_f11_SourceFile_0_module_body();
gea_body_region_node_f14_SourceFile_0_module_body();
gea_body_region_node_f12_SourceFile_0_module_body();
gea_body_region_node_f15_SourceFile_0_module_body();
gea_body_region_node_f13_SourceFile_0_module_body();
gea_body_region_node_f9_SourceFile_0_module_body();
gea_body_region_node_f8_SourceFile_0_module_body();
gea_body_region_node_f6_SourceFile_0_module_body();
gea_body_region_node_f17_SourceFile_0_module_body();
gea_body_region_node_f0_SourceFile_0_module_body();
gea_body_region_node_f20_SourceFile_0_module_body();
gea::detail::drainPromiseJobs();
}
