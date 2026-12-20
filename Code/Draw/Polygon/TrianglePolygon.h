#pragma once

#include "PolygonBase.h"

class TrianglePolygon : public PolygonBase {
private:
	static constexpr std::array<PolygonBase::Vertex, 3> vertices = { {
		{ {  0.0f,  0.5f, 0.0f }, { 1.0f, 0.0f, 0.0f, 0.8f }, { 0.5f, 0.0f } }, // 上頂点（赤色）
		{ {  0.5f, -0.5f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.8f }, { 1.0f, 1.0f } }, // 右下頂点（緑色）
		{ { -0.5f, -0.5f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.8f }, { 0.0f, 1.0f } }, // 左下頂点（青色）
	} };

	static constexpr std::array<uint16_t, 3> indices = { 0, 1, 2 };

public:
	TrianglePolygon() : PolygonBase(
		3, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST,
		vertices, indices
	){}
};