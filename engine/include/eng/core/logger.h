#include <eng/core/log.h>
#include <vector>
#include <sstream>
#include <utility>


namespace eng
{
#ifndef LOGGER_H
#define LOGGER_H
	class Logger
	{
	public:
		Logger();
		static Logger& Instance()
		{
			return *m_instance;
		}
		void AddSink(ILogSink& sink);
		void RemoveSink(ILogSink& sink);

		template<typename... Args>
		void Info(Args&&... args)
		{
			WriteValues(Level::Info, std::forward<Args>(args)...);
		}
		template<typename... Args>
		void Warning(Args&&... args)
		{
			WriteValues(Level::Warning, std::forward<Args>(args)...);
		}
		template<typename... Args>
		void Error(Args&&... args)
		{
			WriteValues(Level::Error, std::forward<Args>(args)...);
		}
		template<typename... Args>
		void WriteValues(Level level, Args&&... args)
		{
			std::ostringstream stream;
			
			(stream << ... << std::forward<Args>(args));

			Write({ level, stream.str() });
		}
		void Write(const Message& message);

		const std::vector<Message>& GetMessageHistory() const;
	private:
		inline static Logger* m_instance;
		std::vector<ILogSink*> m_sinks;
		std::vector<Message> m_messageHistory;
	};
#endif // !LOGGER_H
}

