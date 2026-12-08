#include "LogMessage.h"
#include <algorithm>
#include <QJsonObject>
#include <QDateTime>

namespace Log
{

	LevelColors Message::s_levelColors{
		Colors::cyan,		// trace,
		Colors::magenta,	// debug,
		Colors::white,		// info,
		Colors::yellow,		// warning,
		Colors::red,		// error,
		Colors::green		// custom
	};

	// Same hues, darkened enough to stay readable on a light row background.
	// The console codes stay those of the dark palette: a console has 16 fixed colors
	// and no theme, so without them every level would print in the default white (15).
	// info keeps white (0x0F) rather than its RGB black (0x00) - black on the console's
	// dark background would be invisible.
	LevelColors Message::s_levelColorsLight{
		Color(0, 110, 110, 0x03),	// trace,
		Color(160, 0, 160, 0x05),	// debug,
		Color(0, 0, 0, 0x0F),		// info,
		Color(180, 120, 0, 0x0E),	// warning,
		Color(200, 0, 0, 0x04),		// error,
		Color(0, 130, 0, 0x02)		// custom
	};

	bool Message::s_levelColorsOverridden = false;

	Message::Message()
		: m_message("")
		, m_level(Level::info)
		, m_customColor(Colors::white)
		, m_useCustomColor(false)
		, m_loggerID(0)
	{

	}
	Message::Message(const std::string& msg)
		: m_message(msg)
		, m_level(Level::info)
		, m_customColor(Colors::white)
		, m_useCustomColor(false)
		, m_loggerID(0)
	{
		normalizeMessage();
	}
	Message::Message(const std::string& msg, Level level)
		: m_message(msg)
		, m_level(level)
		, m_customColor(Colors::white)
		, m_useCustomColor(false)
		, m_loggerID(0)
	{
		normalizeMessage();
	}
	Message::Message(const std::string& msg, Level level, const Color& col)
		: m_message(msg)
		, m_level(level)
		, m_customColor(col)
		, m_useCustomColor(true)
		, m_loggerID(0)
	{
		normalizeMessage();
	}
	Message::Message(const char* msg)
		: m_message(msg)
		, m_level(Level::info)
		, m_customColor(Colors::white)
		, m_useCustomColor(false)
		, m_loggerID(0)
	{
		normalizeMessage();
	}
	Message::Message(const char* msg, Level level)
		: m_message(msg)
		, m_level(level)
		, m_customColor(Colors::white)
		, m_useCustomColor(false)
		, m_loggerID(0)
	{
		normalizeMessage();
	}
	Message::Message(const char* msg, Level level, const Color& col)
		: m_message(msg)
		, m_level(level)
		, m_customColor(col)
		, m_useCustomColor(true)
		, m_loggerID(0)
	{
		normalizeMessage();
	}

	Message::Message(const Message& other)
		: m_message(other.m_message)
		, m_level(other.m_level)
		, m_customColor(other.m_customColor)
		, m_useCustomColor(other.m_useCustomColor)
		, m_dateTime(other.m_dateTime)
		, m_loggerID(other.m_loggerID)
	{

	}

	Message::~Message()
	{

	}
	Message& Message::operator=(const std::string& text)
	{
		m_message = text;
		normalizeMessage();
		return *this;
	}
	Message& Message::operator=(const Message& other)
	{
		m_message = other.m_message;
		m_level = other.m_level;
		m_customColor = other.m_customColor;
		m_useCustomColor = other.m_useCustomColor;
		m_dateTime = other.m_dateTime;
		m_loggerID = other.m_loggerID;
		return *this;
	}
	Message Message::operator+(const Message& other) const
	{
		return Message(m_message + other.m_message, m_level);
	}
	Message& Message::operator+=(const Message& other)
	{
		m_message += other.m_message;
		normalizeMessage();
		return *this;
	}

	bool Message::operator==(const Message& other) const
	{
		if (m_level != other.m_level)
			return false;
		if (m_useCustomColor != other.m_useCustomColor)
			return false;
		if (m_customColor != other.m_customColor)
			return false;
		if (m_message.size() != other.m_message.size())
			return false;
		if(m_loggerID != other.m_loggerID)
			return false;
		if (m_message == other.m_message)
			return true;
		
		return false;
	}
	bool Message::operator!=(const Message& other) const
	{
		if (m_level != other.m_level)
			return true;
		if (m_useCustomColor != other.m_useCustomColor)
			return true;
		if (m_customColor != other.m_customColor)
			return true;
		if (m_message.size() != other.m_message.size())
			return true;
		if (m_loggerID != other.m_loggerID)
			return true;
		if (m_message == other.m_message)
			return false;
		return true;
	}

	void Message::setText(const std::string& text)
	{
		m_message = text;
		normalizeMessage();
	}
	void Message::setText(const char* text)
	{
		m_message = std::string(text);
		normalizeMessage();
	}
	const std::string& Message::getText() const
	{
		return m_message;
	}

	void Message::setColor(const Color& color)
	{
		m_customColor = color;
	}
	const Color& Message::getColor() const
	{
		if (m_level != Level::custom && !m_useCustomColor)
			return getLevelColor(m_level);
		return m_customColor;
	}

	void Message::setLevel(Level level)
	{
		m_level = level;
		if (m_level != Level::custom)
		{
			m_useCustomColor = false;
			m_customColor = Colors::white;
		}
		else
		{
			if (!m_useCustomColor)
			{
				m_useCustomColor = true;
				m_customColor = getLevelColor(m_level);
			}
		}
	}
	Level Message::getLevel() const
	{
		return m_level;
	}
	std::string Message::getLevelString() const
	{
		return Utilities::getLevelStr(m_level);
	}
	void Message::updateTimestamp()
	{
		m_dateTime.update();
	}
	const DateTime& Message::getDateTime() const
	{
		return m_dateTime;
	}

	std::string Message::toString(DateTime::Format format) const
	{
		return m_dateTime.toString(format) + " " +
			Utilities::getLevelStr(m_level) +
			m_message;
	}
	QJsonValue Message::toJson() const
	{
		QJsonObject obj;
		obj["id"] = (int)getLoggerID();
		obj["level"] = (int)getLevel();
		obj["text"] = QString::fromUtf8(m_message.c_str(), m_message.size());
		obj["color"] = getColor().getRGBStr().c_str();
		obj["customColor"] = m_level == Level::custom || m_useCustomColor;
		obj["dateTime"] = static_cast<double>(getDateTime().toQDateTime().toMSecsSinceEpoch());
		return obj;
	}
	bool Message::fromJson(const QJsonValue& value)
	{
		if (!value.isObject())
			return false;
		QJsonObject obj = value.toObject();
		if (!obj.contains("id") || !obj.contains("level") || !obj.contains("text") || !obj.contains("color") || !obj.contains("dateTime"))
			return false;
		m_loggerID = (LoggerID)obj["id"].toInt();
		m_level = (Level)obj["level"].toInt();
		m_message = obj["text"].toString().toUtf8().toStdString();
		m_customColor.fromRGBStr(obj["color"].toString().toStdString());
		if (obj.contains("customColor"))
			m_useCustomColor = obj["customColor"].toBool();
		else
		{
			// Files from before 1.2.1 carry no flag and always hold the writer's
			// resolved color: a stock dark/light level color means "not custom".
			const std::string rgb = m_customColor.getRGBStr();
			m_useCustomColor = m_level == Level::custom ||
				(rgb != getStockLevelColor(m_level, true).getRGBStr() &&
				 rgb != getStockLevelColor(m_level, false).getRGBStr());
		}
		const QJsonValue dt = obj["dateTime"];
		if (dt.isDouble())
		{
			m_dateTime = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(dt.toDouble()));
		}
		else if (dt.isString())
		{
			const QString s = dt.toString();
			bool numeric = false;
			const qint64 ms = s.toLongLong(&numeric);
			if (numeric)
				m_dateTime = QDateTime::fromMSecsSinceEpoch(ms);
			else
				m_dateTime.fromString(s.toStdString(), Log::DateTime::Format::yearMonthDay | Log::DateTime::Format::hourMinuteSecondMillisecond);
		}
		else
			return false;
		return true;
	}

	const Color& Message::getLevelColor(Level l)
	{
		const LevelColors& colors = getLevelColors();
		switch (l)
		{
			case Level::trace:    return colors.trace;
			case Level::debug:    return colors.debug;
			case Level::info:     return colors.info;
			case Level::warning:  return colors.warning;
			case Level::error:    return colors.error;
			case Level::custom:   return colors.custom;
		}
		return Colors::white;
	}
	const Color& Message::getStockLevelColor(Level l, bool dark)
	{
		// Same as the s_levelColors initializer; that one can be replaced by setLevelColors().
		static const LevelColors stockDark{ Colors::cyan, Colors::magenta, Colors::white,
											Colors::yellow, Colors::red, Colors::green };
		const LevelColors& c = dark ? stockDark : s_levelColorsLight;
		switch (l)
		{
			case Level::trace:    return c.trace;
			case Level::debug:    return c.debug;
			case Level::info:     return c.info;
			case Level::warning:  return c.warning;
			case Level::error:    return c.error;
			case Level::custom:   return c.custom;
		}
		return Colors::white;
	}
	const LevelColors& Message::getLevelColors()
	{
		if (!s_levelColorsOverridden && !Color::isDarkTheme())
			return s_levelColorsLight;
		return s_levelColors;
	}
	void Message::setLevelColors(const LevelColors& colors)
	{
		s_levelColors = colors;
		s_levelColorsOverridden = true;
	}

	void Message::sort(std::vector<Message>& messages, SortType type)
	{
		switch (type)
		{
			case SortType::timeAscending:
				std::sort(messages.begin(), messages.end(), [](const Message& a, const Message& b) 
					{ 
						return a.m_dateTime.getTime() < b.m_dateTime.getTime();
					});
				break;
			case SortType::timeDescending:
				std::sort(messages.begin(), messages.end(), [](const Message& a, const Message& b) { return a.m_dateTime > b.m_dateTime; });
				break;
		}
	}

	void Message::normalizeMessage()
	{
		while ( m_message.find_last_of("\n") == m_message.size() - 1 && 
				m_message.size() > 0)
		{
			m_message.erase(m_message.size() - 1, 1);
		}
	}
}