#pragma once

class Timer
{
public:
    Timer();

    void Start(float time);
    void Update(float deltaTime);
    void Reset();
    void Stop();

    bool IsFinished() const;
    bool IsRunning() const;

    float GetElapsedTime() const;
    float GetRemainingTime() const;

private:
    float m_Duration;
    float m_ElapsedTime;

    bool m_IsRunning;
    bool m_IsFinished;
};