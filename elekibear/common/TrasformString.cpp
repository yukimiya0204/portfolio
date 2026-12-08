#include "TransformString.h"

#include <windows.h>
#include <filesystem>

namespace fs = std::filesystem;

std::string TransformString::WideToUtf8(const std::wstring& wstr) {
	if (wstr.empty()) return {};
	const int size = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
	std::string out(size - 1, '\0');
	WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, out.data(), size, nullptr, nullptr);
	return out;
}

std::wstring TransformString::Utf8ToWide(const std::string& str) {
	if (str.empty()) return {};
	const int size = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, nullptr, 0);
	std::wstring out(size - 1, L'\0');
	MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, out.data(), size);
	return out;
}


std::string TransformString::GetPath(const std::string& fileName) {
	fs::path p(fileName);
	std::string output = p.parent_path().string();
	
	size_t index = output.rfind(projectName);
	if (index == std::string::npos) { DebugString(fileName, "GetPath"); return {}; }

	return output.substr(index + projectName.length());
}

std::string TransformString::GetFileName(const std::string& path) {
	fs::path p(path);
	return p.filename().string();
}

std::string TransformString::GetFileExtension(const std::string& path) {
	size_t index = path.rfind('.');
	if(index == std::string::npos) { DebugString(path, "GetFileExtension"); return {}; }
	return path.substr(index + 1);
}

std::wstring TransformString::ReplaceExtension(const std::wstring& path, const std::wstring& ext) {
	fs::path p(path);
	p.replace_extension(ext);
	return p.wstring();
}



void TransformString::DebugString(const std::string& str, const std::string& funcName) {
	OutputDebugStringA((str + ": error" + " in " + funcName).c_str());
}

