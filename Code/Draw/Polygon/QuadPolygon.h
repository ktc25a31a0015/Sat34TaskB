#pragma once

#include "PolygonBase.h"

class QuadPolygon : public PolygonBase {
private:
	static constexpr std::array<PolygonBase::Vertex, 4> vertices = { {
		{ { -0.5f,  0.5f, 0.0f }, { 0.0f, 1.0f, 0.0f, 1.0f }, { 0.0f, 0.0f } }, // 左上頂点
		{ {  0.5f,  0.5f, 0.0f }, { 0.0f, 1.0f, 0.0f, 1.0f }, { 1.0f, 0.0f } }, // 右上頂点
		{ { -0.5f, -0.5f, 0.0f }, { 0.0f, 1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f } }, // 左下頂点
		{ {  0.5f, -0.5f, 0.0f }, { 0.0f, 1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f } }, // 右下頂点
	} };

	static constexpr std::array<uint16_t, 4> indices = { 0, 1, 2, 3 };

public:
	QuadPolygon() : PolygonBase(
		4, D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP,
		vertices, indices
	) {}
};