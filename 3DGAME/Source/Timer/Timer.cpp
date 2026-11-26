#include "Timer.h"

Timer::Timer()
    : m_Duration(0.0f)
    , m_ElapsedTime(0.0f)
    , m_IsRunning(false)
    , m_IsFinished(false)
{
}

// 指定時間の計測を開始
void Timer::Start(float time)
{
    m_Duration = time;
    m_ElapsedTime = 0.0f;

    m_IsFinished = (time <= 0.0f);
    m_IsRunning = !m_IsFinished;
}

// 経過時間を更新
void Timer::Update(float deltaTime)
{
    if (!m_IsRunning)
    {
        return;
    }

    m_ElapsedTime += deltaTime;

    if (m_ElapsedTime >= m_Duration)
    {
        m_ElapsedTime = m_Duration;
        m_IsRunning = false;
        m_IsFinished = true;
    }
}

// 時間をリセット
void Timer::Reset()
{
    m_Duration = 0.0f;
    m_ElapsedTime = 0.0f;
    m_IsRunning = false;
    m_IsFinished = false;
}

// 計測を停止
void Timer::Stop()
{
    m_IsRunning = false;
}

// 指定時間が経過したか
bool Timer::IsFinished() const
{
    return m_IsFinished;
}

// 計測中か
bool Timer::IsRunning() const
{
    return m_IsRunning;
}

// 経過時間を取得
float Timer::GetElapsedTime() const
{
    return m_ElapsedTime;
}

// 残り時間を取得
float Timer::GetRemainingTime() const
{
    float remainingTime = m_Duration - m_ElapsedTime;

    if (remainingTime < 0.0f)
    {
        return 0.0f;
    }

    return remainingTime;
}