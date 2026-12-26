#pragma once

#include "Singleton.h"

#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>

// イベントの購読登録と発行を管理するクラス
class EventDispatcher final : public Singleton<EventDispatcher> {
	friend class Singleton<EventDispatcher>;

private:
	EventDispatcher() = default;
	~EventDispatcher() = default;

public:
	using Callback = std::function<void()>;
	using ListenerId = std::uint64_t;

private:
	// ディスパッチャーの寿命を監視するための内部データ
	struct State
	{
		std::unordered_map<ListenerId, Callback> listeners;
		ListenerId nextId = 1;
	};

public:
	// イベントの種類
	enum EEventType {
		None,

		// マウスのイベント
		MouseLeftDown,
		MouseRightDown,
		MouseLeftUp,
		MouseRightUp,
	};

	// RAII 用の接続ハンドル
	class Connection {
	public:
		Connection() = default;
		Connection(std::weak_ptr<State> state, ListenerId id)
			: _state(std::move(state)), _id(id) {}

		// コピー禁止
		Connection(const Connection&) = delete;
		Connection& operator=(const Connection&) = delete;
		
		// ムーブは許可
		Connection(Connection&& other) noexcept
			: _state(std::move(other._state)), _id(other._id) {
			other._id = 0;
		}
		Connection& operator=(Connection&& other) noexcept {
			if (this != &other) {
				disconnect();
				_state = std::move(other._state);
				_id = other._id;
				other._id = 0;
			}

			return *this;
		}

		// デストラクタで自動的に解除
		~Connection() {
			disconnect();
		}

	private:
		std::weak_ptr<State> _state;
		ListenerId _id = 0;

	public:
		// 明示的な解除
		void disconnect() {
			if (_id != 0) {
				if (auto state = _state.lock()) {
					state->listeners.erase(_id);
				}

				_id = 0;
			}
		}
	};

private:
	// 購読者リスト
	std::unordered_map<EEventType, std::shared_ptr<State>> _subscribers;

public:
	// イベント購読登録
	// 返り値のハンドラをメンバ変数などで必ず持つこと
	[[nodiscard]] Connection subscribe(EEventType event, Callback callback);

	// イベント発行
	void publish(EEventType event);
};