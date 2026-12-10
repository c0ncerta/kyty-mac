#ifndef KYTY_COMMON_SYSTEM_INFO_H_
#define KYTY_COMMON_SYSTEM_INFO_H_

#include <string>
#include <string_view>

namespace Common {

struct SystemInfo {
	std::string ProcessorName;
};

[[nodiscard]] SystemInfo GetSystemInfo();

// Report the execution environment, not the graphical backend or physical GPU.
// A native ARM64 guest translator would be a separate execution mode; an ARM64
// process alone is not evidence that it exists or that guest execution works.
enum class HostExecutionMode {
	NativeX86_64,
	RosettaX86_64,
	Arm64Process,
	Unknown,
};

[[nodiscard]] HostExecutionMode GetHostExecutionMode() noexcept;
[[nodiscard]] std::string_view DescribeHostExecutionMode(HostExecutionMode mode) noexcept;

} // namespace Common

#endif /* KYTY_COMMON_SYSTEM_INFO_H_ */
