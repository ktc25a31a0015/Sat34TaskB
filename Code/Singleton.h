#pragma once

#include <concepts>
#include <type_traits>

// シングルトンの制約を定義
template<typename T>
concept SingletonConstraints =
	!std::default_initializable<T> &&	// 外部からデフォルト構築出来ないこと
	!std::copyable<T> &&				// コピー不可能であること
	!std::movable<T>;					//　ムーブ不可能であること

/**
 * @brief コンストラクタは public にしない
 * 
 * friend class Singleton<T>; をつける
 */
template<class T>
class Singleton {
protected:
	Singleton() = default;
	~Singleton() = default;

private:
	// コピー、ムーブのコンストラクタを禁止する
	Singleton(const Singleton&) = delete;
	Singleton(Singleton&&) = delete;

	// コピー、ムーブの代入演算子を禁止する
	Singleton& operator =(const Singleton&) = delete;
	Singleton& operator =(Singleton&&) = delete;

public:
	// Mayer's Singleton
	// C++ 11 以降、スレッドセーフ
	// C++ 20 以降の requires節で制約を強制
	static T& instance() requires SingletonConstraints<T> {
		static T mInstance;
		return mInstance;
	}
};