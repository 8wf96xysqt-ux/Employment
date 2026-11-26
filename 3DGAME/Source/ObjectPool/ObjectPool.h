#pragma once
#include <cstddef>
#include <memory>
#include <vector>

template<typename T>
class ObjectPool
{
public:
    // 指定数のオブジェクトを事前に生成する
    explicit ObjectPool(std::size_t size)
    {
        m_Objects.reserve(size);

        for (std::size_t i = 0; i < size; ++i)
        {
            m_Objects.push_back(std::make_unique<T>());
        }
    }

    // 未使用のオブジェクトを取得する
    // 戻り値：取得したオブジェクト。空きがない場合は nullptr
    T* Get()
    {
        for (const auto& object : m_Objects)
        {
            if (!object->IsActive())
            {
                // 前回の使用状態を初期化して再利用する
                object->Reset();
                return object.get();
            }
        }

        return nullptr;
    }

    // プール内のオブジェクト一覧を取得する
    std::vector<std::unique_ptr<T>>& GetObjects()
    {
        return m_Objects;
    }

    // 読み取り用の参照を取得する
    const std::vector<std::unique_ptr<T>>& GetObjects() const
    {
        return m_Objects;
    }

private:
    // オブジェクトの所有権を保持する
    std::vector<std::unique_ptr<T>> m_Objects;
};
