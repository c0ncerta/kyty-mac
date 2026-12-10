#include "common/systemInfo.h"

#include "common/assert.h"
#include "cpuinfo.h"

#if defined(__APPLE__) && defined(__x86_64__)
#include <cerrno>
#include <sys/sysctl.h>
#endif

namespace Common {

SystemInfo GetSystemInfo() {
	static const bool initialized = cpuinfo_initialize();
	EXIT_IF(!initialized);

	const auto* package = cpuinfo_get_package(0);
	EXIT_IF(package == nullptr);

	return {package->name};
}

HostExecutionMode GetHostExecutionMode() noexcept {
#if defined(__x86_64__) || defined(_M_X64)
#if defined(__APPLE__)
	int translated = 0;
	size_t size = sizeof(translated);
	if (sysctlbyname("sysctl.proc_translated", &translated, &size, nullptr, 0) == 0) {
		return translated == 1 ? HostExecutionMode::RosettaX86_64
		                       : HostExecutionMode::NativeX86_64;
	}
	// The key may be absent on systems without Rosetta.
	if (errno != ENOENT) {
		return HostExecutionMode::Unknown;
	}
#endif
	return HostExecutionMode::NativeX86_64;
#elif defined(__aarch64__) || defined(_M_ARM64)
	return HostExecutionMode::Arm64Process;
#else
	return HostExecutionMode::Unknown;
#endif
}

std::string_view DescribeHostExecutionMode(HostExecutionMode mode) noexcept {
	switch (mode) {
		case HostExecutionMode::NativeX86_64: return "native x86-64 process";
		case HostExecutionMode::RosettaX86_64: return "x86-64 process under Rosetta";
		case HostExecutionMode::Arm64Process: return "ARM64 process (guest translator not implemented)";
		case HostExecutionMode::Unknown: return "unknown process execution mode";
	}
	return "unknown process execution mode";
}

} // namespace Common
