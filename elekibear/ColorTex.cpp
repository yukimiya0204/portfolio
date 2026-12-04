#include "ColorTex.h"

HRESULT ColorTex::result = S_OK;


ColorTex::ColorTex(const uint32_t colorCode) : _colorCode(colorCode) {
	Init();
}

ColorTex::~ColorTex() {
}

void ColorTex::Init() {
	CreateTextureBuffer(_width, _height);
	CreateTextureView();

	CreateTextureData();
}

void ColorTex::CreateTextureData() {
	std::vector<unsigned char > data(_width * _height * 4); // RGBAの4チャンネル

	unsigned char r = (_colorCode >> 16) & 0xFF;
	unsigned char g = (_colorCode >> 8) & 0xFF;
	unsigned char b = _colorCode & 0xFF;

	// 1ピクセルずつRGBAの値を設定
	for(size_t i = 0; i < data.size(); i += 4) {
		data[i + 0] = r; // R
		data[i + 1] = g; // G
		data[i + 2] = b; // B
		data[i + 3] = 255; // A
	}

	auto result = _textureBuffer->WriteToSubresource(0, nullptr, data.data(), _width * 4, data.size());
	if(FAILED(result)) {
		assert(0);
	}
}

