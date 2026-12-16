#pragma once
#pragma once

#include <string>

namespace TransformString{
  static const std::string projectName = "elekibear";

	std::string WideToUtf8(const std::wstring& wstr);
	std::wstring Utf8ToWide(const std::string& str);
	std::string GetPath(const std::string& path);
	std::string GetFileName(const std::string& path);
	std::string GetFileExtension(const std::string& path);
	std::wstring ReplaceExtension(const std::wstring& path, const std::wstring& ext);

	void DebugString(const std::string& str, const std::string& funcName);
}