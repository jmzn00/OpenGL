#ifndef STOPWATCH_H
#define STOPWATCH_H

#include <chrono>
#include <utility>

namespace eng
{
	class Stopwatch
	{
		using Clock = std::chrono::steady_clock;
		Clock::time_point m_start = Clock::now();

	public:
		void Reset() { m_start = Clock::now(); }

		double ElapsedMs() const
		{
			return std::chrono::duration<double, std::milli>(
				Clock::now() - m_start).count();
		}
	};

	template<typename Callback>
	class ScopeTimer
	{
		Stopwatch m_timer;
		Callback m_onFinished;

	public:
		explicit ScopeTimer(Callback onFinished)
			: m_onFinished(std::move(onFinished))
		{
		}
		ScopeTimer(const ScopeTimer&) = delete;
		ScopeTimer& operator=(const ScopeTimer&) = delete;

		~ScopeTimer()
		{
			m_onFinished(m_timer.ElapsedMs());
		}
	};
}
#endif // !STOPWATCH_H
