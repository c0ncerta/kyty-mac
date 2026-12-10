#include "graphics/shader/diag/computeCapture.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

namespace {

using namespace Libs::Graphics::ShaderDiag;
namespace fs = std::filesystem;

void Check(bool condition, const char* message) {
	if (!condition) {
		throw std::runtime_error(message);
	}
}

struct TempDirectory {
	fs::path path = fs::temp_directory_path() /
	                ("shader-capture-test-" + std::to_string(
	                     std::chrono::steady_clock::now().time_since_epoch().count()));

	TempDirectory() { Check(fs::create_directory(path), "failed to create test directory"); }
	~TempDirectory() {
		std::error_code ec;
		fs::remove_all(path, ec);
	}
};

std::vector<uint8_t> ReadFile(const fs::path& path) {
	std::ifstream file(path, std::ios::binary);
	Check(file.is_open(), "failed to read fixture file");
	return {std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
}

void WriteFile(const fs::path& path, std::span<const uint8_t> data) {
	std::ofstream file(path, std::ios::binary);
	file.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
	Check(file.good(), "failed to write fixture file");
}

CapturedComputeDispatch MakeFixture() {
	CapturedComputeDispatch cap;
	cap.seq = 10;
	cap.tick = 20;
	cap.shader_id = 30;
	cap.shader_hash = 0x42;
	cap.wave_size = 32;
	cap.local_size[0] = 8;
	cap.group_count[0] = 4;
	cap.use_thread_dimensions = true;
	cap.emulate_int64_atomics = true;
	cap.scalar_graphics_subgroups = true;
	cap.code = {0xbf810000u}; // synthetic s_endpgm
	cap.back_code = {0x01020304};
	cap.user_data = {1, 2, 3};
	cap.push_data = {4, 5};
	cap.flattened_srt = {6, 7};
	cap.spirv = {0x07230203};
	cap.msl_source = "// synthetic fixture (not an extracted shader)";
	cap.msl_entry_point = "test_main";
	cap.argument_buffer_slot = 2;
	cap.push_constant_slot = 3;
	cap.buffer_size_arg_id = 9;
	cap.buffer_size_count = 1;
	cap.buffer_size_constants = {7};
	cap.blob = {0, 1, 2, 3, 4, 5, 6, 7};
	CapturedBufferDesc buffer;
	buffer.descriptor_index = 1;
	buffer.source_index = 2;
	buffer.guest_address = 0x1000;
	buffer.guest_size = 4;
	buffer.written = true;
	buffer.raw_vsharp = {1, 2, 3, 4};
	buffer.pre_mtl_offset = 0;
	buffer.pre_mtl_size = 4;
	buffer.pre_guest_offset = 4;
	buffer.pre_guest_size = 4;
	// No POST payload: even a hung dispatch must be serializable.
	cap.buffers.push_back(buffer);
	cap.srt_pages.push_back({0x2000, 4, 0});
	return cap;
}

void TestSerialization() {
	TempDirectory temp;
	auto cap = MakeFixture();
	std::string error;
	Check(SaveCapturedDispatch(temp.path.string(), cap, &error), "save fixture");
	const auto first = temp.path / "dispatch_000010_0000000000000042.kcsd";
	Check(fs::exists(first), "capture filename");
	Check(fs::exists(temp.path / "dispatch_000010_0000000000000042.json"), "manifest filename");

	CapturedComputeDispatch loaded;
	Check(LoadCapturedDispatchFile(first.string(), loaded, &error), "load fixture");
	Check(loaded.code == cap.code && loaded.blob == cap.blob &&
	          loaded.buffers.size() == 1 && loaded.buffers.front().written &&
	          loaded.buffers.front().post_mtl_offset == UINT64_MAX && loaded.srt_pages.size() == 1,
	      "roundtrip fields");
	Check(loaded.Slice(4, 4).size() == 4 && loaded.Slice(UINT64_MAX, 4).empty() &&
	          loaded.Slice(7, UINT64_MAX).empty(),
	      "slice bounds");
	const auto original = ReadFile(first);
	Check(SaveCapturedDispatch((temp.path / "roundtrip").string(), loaded, &error), "resave");
	Check(original == ReadFile(temp.path / "roundtrip" / first.filename()), "byte-exact roundtrip");

	cap.seq = 2;
	Check(SaveCapturedDispatch(temp.path.string(), cap, &error), "save second dispatch");
	std::vector<CapturedComputeDispatch> directory;
	Check(LoadCapturedDispatchDirectory(temp.path.string(), directory, &error) &&
	          directory.size() == 2 && directory[0].seq == 2 && directory[1].seq == 10,
	      "directory order and extension filtering");

	cap.buffers[0].pre_mtl_offset = UINT64_MAX;
	Check(!SaveCapturedDispatch(temp.path.string(), cap, &error), "reject invalid buffer offset");
	cap.buffers[0].pre_mtl_offset = 0;
	cap.srt_pages[0].size = UINT64_MAX;
	Check(!SaveCapturedDispatch(temp.path.string(), cap, &error), "reject invalid SRT page");
}

void TestMalformedCapture() {
	TempDirectory temp;
	auto cap = MakeFixture();
	std::string error;
	Check(SaveCapturedDispatch(temp.path.string(), cap, &error), "save malformed test input");
	const auto original = ReadFile(temp.path / "dispatch_000010_0000000000000042.kcsd");
	const auto path = temp.path / "malformed.kcsd";
	CapturedComputeDispatch loaded;
	const auto expect_invalid = [&](std::span<const uint8_t> bytes) {
		WriteFile(path, bytes);
		loaded = cap;
		Check(!LoadCapturedDispatchFile(path.string(), loaded, &error) && !error.empty(),
		      "reject malformed capture");
		Check(loaded.code.empty() && loaded.blob.empty(), "no partially loaded output");
	};

	expect_invalid(std::span<const uint8_t>(original).first(3));
	expect_invalid(std::span<const uint8_t>(original).first(original.size() - 1));
	auto bad = original;
	bad[4] = 0xff; // invalid version
	expect_invalid(bad);
	bad = original;
	bad.push_back(0);
	expect_invalid(bad);
	bad = original;
	// Locate pre_mtl_offset in the fixture's single 113-byte buffer record,
	// followed by one page table, blob length and blob payload.
	const size_t offset = bad.size() - cap.blob.size() - 8 - 24 - 8 - 113 + 65;
	bad[offset] = 0xff;
	expect_invalid(bad);

	std::vector<CapturedComputeDispatch> captures = {cap};
	Check(!LoadCapturedDispatchDirectory(temp.path.string(), captures, &error) &&
	          captures.empty(),
	      "reject directory containing invalid capture without partial output");
	Check(fs::create_directory(temp.path / "empty"), "create empty directory");
	Check(!LoadCapturedDispatchDirectory((temp.path / "empty").string(), captures, &error),
	      "reject empty capture directory");
}

} // namespace

int main() {
	try {
		TestSerialization();
		TestMalformedCapture();
		std::cout << "All synthetic shader capture tests PASSED\n";
		return 0;
	} catch (const std::exception& error) {
		std::cerr << "Shader capture tests FAILED: " << error.what() << '\n';
		return 1;
	}
}
