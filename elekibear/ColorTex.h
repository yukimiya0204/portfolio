#pragma once

#include "BaseTex.h"

#include <cstdint>
#include <string>
#include <vector>


class ColorTex : public BaseTex
{
private: 
	static HRESULT result;

	static constexpr unsigned int _width = 4; // テクスチャの幅
	static constexpr unsigned int _height = 4; // テクスチャの高さ

	uint32_t _colorCode;

	void CreateTextureData() override;


public:
 ColorTex(const uint32_t colorCode); // 単色テクスチャの作成
	~ColorTex();

	void Init() override;
	
};