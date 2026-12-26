#include "EventDispatcher.h"

[[nodiscard]] EventDispatcher::Connection EventDispatcher::subscribe(EEventType event, Callback callback) {
	// 対応する構造体がないなら追加
	if (!_subscribers.contains(event)) {
		_subscribers.emplace(event, std::make_shared<State>());
	}

	auto& state = _subscribers[event];
	ListenerId id = state->nextId++;
	state->listeners.emplace(id, std::move(callback));

	return Connection(state, id);
}

void EventDispatcher::publish(EEventType event) {
	// 対応する構造体がないならスルー
	if (!_subscribers.contains(event)) return;

	// コールバック内での解除・追加に備えてコピーを回す
	auto currListeners = _subscribers[event]->listeners;
	// 登録されているすべてのコールバック関数を呼び出す
	for (auto& [id, callback] : currListeners) {
		if (!callback) continue;

		callback();
	}
}