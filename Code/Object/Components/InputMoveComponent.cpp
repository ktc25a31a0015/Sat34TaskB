#include "InputMoveComponent.h"

#include "../../Window/Input.h"
#include "../GameObjects/GameObject.h"

void InputMoveComponent::update(GameObject& owner) {
	auto& input = Input::instance();

	// 移動入力を確認する
	bool up	   = input.getKey('W') || input.getKey(VK_UP);
	bool down  = input.getKey('S') || input.getKey(VK_DOWN);
	bool left  = input.getKey('A') || input.getKey(VK_LEFT);
	bool right = input.getKey('D') || input.getKey(VK_RIGHT);

	// 全ての入力が無ければ強制終了
	if (!up && !down && !left && !right) return;

	owner.addPosition(
		right ? _moveValue : left ? -_moveValue : 0.f,
		0.f,
		up ? _moveValue : down ? -_moveValue : 0.f
	);
}