#pragma once

#include "PolygonBase.h"

class QuadPolygon : public PolygonBase {
private:
	static constexpr std::array<PolygonBase::Vertex, 4> vertices = { {
		{ { -0.5f,  0.5f, 0.0f }, { 1, 1, 1, 1 }, { 0, 0 } }, // 左上頂点
		{ {  0.5f,  0.5f, 0.0f }, { 1, 1, 1, 1 }, { 1, 0 } }, // 右上頂点
		{ { -0.5f, -0.5f, 0.0f }, { 1, 1, 1, 1 }, { 0, 1 } }, // 左下頂点
		{ {  0.5f, -0.5f, 0.0f }, { 1, 1, 1, 1 }, { 1, 1 } }, // 右下頂点
	} };

	static constexpr std::array<uint16_t, 4> indices = { 0, 1, 2, 3 };

public:
	QuadPolygon() : PolygonBase(
		4, D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP,
		vertices, indices
	) {}
};