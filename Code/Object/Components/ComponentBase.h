#pragma once

class GameObject; // 循環参照防止

// コンポーネントの基底クラス
class ComponentBase {
public:
	ComponentBase() = default;
	virtual ~ComponentBase() = default;

	// コピーを明示的に禁止する
	ComponentBase(const ComponentBase&) = delete;
	ComponentBase& operator=(const ComponentBase&) = delete;

	// ムーブを明示的に許可する
	ComponentBase(ComponentBase&&) = default;
	ComponentBase& operator=(ComponentBase&&) = default;

public:
	virtual void initialize(GameObject& owner) {}
	virtual void update(GameObject& owner) {}
};