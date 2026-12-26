#pragma once

#include "Singleton.h"

#include <functional>
#include <unordered_map>
#include <vector>

enum EEventType {
	None,

	// マウスのイベント
	MouseLeftDown,
	MouseRightDown,
	MouseLeftUp,
	MouseRightUp,
};

// イベントの購読登録と発行を管理するクラス
class EventDispatcher final : public Singleton<EventDispatcher> {
	friend class Singleton<EventDispatcher>;

private:
	EventDispatcher() = default;
	~EventDispatcher() = default;

public:
	using Callback = std::function<void()>;

private:
	// 購読者リスト
	std::unordered_map<EEventType, std::vector<Callback>> _subscribers;

public:
	// イベント購読登録
	void subscribe(EEventType event, Callback callback);

	// イベント発行
	void publish(EEventType event);
};