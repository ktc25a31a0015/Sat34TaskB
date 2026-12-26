#include "EventDispatcher.h"

void EventDispatcher::subscribe(EEventType event, Callback callback) {
	// 対応するコールバック関数リストに追加
	_subscribers[event].emplace_back(callback);
}

void EventDispatcher::publish(EEventType event) {
	// 対応するコールバック関数リストを取得
	auto it = _subscribers.find(event);
	// イベントが購読中なら
	if (it != _subscribers.end()) {
		// 登録されているすべてのコールバック関数を呼び出す
		for (auto& callback : it->second) {
			callback();
		}
	}
}