#include "Actor.h"
#include "Application.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"
#include "BaseTex.h"
#include "ColorTex.h"

Actor::Actor()
{
	_texture = nullptr;
	_colorTex = nullptr;
}

Actor::~Actor() {
}


void Actor::Init() {
}

void Actor::Update() {
}

void Actor::Draw() {


}

void Actor::CreateVertexView() {
	
}


void Actor::CreateIndexView() {
	
}

void Actor::CreateWorldView()
{
}

void Actor::DescriptorHeapInit() {
}

