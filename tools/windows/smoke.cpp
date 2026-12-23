#define NOMINMAX
#include <windows.h>
#include <array>
#include <atomic>
#include <thread>
#include <cstdio>
#if !defined(_M_X64) || !defined(__clang__)
#error Expected clang-cl targeting x64
#endif
static_assert(sizeof(void*) == 8 && __cplusplus >= 202002L);
#ifdef BUILD_DLL
extern "C" __declspec(dllexport) int probe(unsigned x) {
#ifdef __SIZEOF_INT128__
  x = static_cast<unsigned>((static_cast<unsigned __int128>(x) << 64) >> 64);
#endif
  return __builtin_expect(x != 0, true) ? __builtin_clz(x) : 32;
}
#else
int main() {
  auto dll = LoadLibraryW(L".\\probe.dll");
  if (!dll) { std::fprintf(stderr, "LoadLibrary error %lu\n", GetLastError()); return 10; }
  auto fn = reinterpret_cast<int(*)(unsigned)>(GetProcAddress(dll, "probe"));
  if (!fn) return 11;
  std::array<unsigned,1> values{2};
  std::atomic<int> result{0};
  std::thread worker([&]{ result.store(fn(values[0])); });
  worker.join();
  if (!FreeLibrary(dll)) return 12;
  return result.load() == 30 ? 0 : 13;
}
#endif
