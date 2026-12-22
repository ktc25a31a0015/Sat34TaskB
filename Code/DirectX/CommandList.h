#pragma once

#include "../Singleton.h"

#include <d3d12.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class CommandAllocator;

class CommandList final : public Singleton<CommandList> {
	friend class Singleton<CommandList>;

private:
	CommandList() = default;
	~CommandList() = default;

private:
	ComPtr<ID3D12GraphicsCommandList> _commandList{};

public:
	/**
	 * @brief コマンドリスト作成
	 * @param commandAllocator コマンドアロケータクラスのインスタンス
	 * @return 生成の可否
	 */
	bool create(const CommandAllocator& commandAllocator) noexcept;

	void reset(const CommandAllocator& commandAllocator) noexcept;

	ComPtr<ID3D12GraphicsCommandList> get() const noexcept;
};