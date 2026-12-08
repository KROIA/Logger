#pragma once

#include "UnitTest.h"
#include "Logger.h"
#include <QJsonObject>


// LG-6 / GitHub #4: a loaded message keeps a level color only if it really was custom.
class TST_messageJson : public UnitTest::Test
{
	TEST_CLASS(TST_messageJson)
public:
	TST_messageJson()
		: Test("TST_messageJson")
	{
		ADD_TEST(TST_messageJson::levelColor_followsReaderTheme);
		ADD_TEST(TST_messageJson::customColor_isKept);
		ADD_TEST(TST_messageJson::legacyFile_stockColorIsNotCustom);
	}

private:
	static bool sameRGB(const Log::Color& a, const Log::Color& b) { return a.getRGBStr() == b.getRGBStr(); }

	// The flag must be honoured: not custom -> color resolves at the reader's theme.
	TEST_FUNCTION(levelColor_followsReaderTheme)
	{
		TEST_START;
		const Log::ThemeMode mode = Log::Color::getThemeMode();
		Log::Color::setThemeMode(Log::ThemeMode::Dark);
		const QJsonValue json = Log::Message("hello", Log::Level::info).toJson();
		TEST_ASSERT_M(!json.toObject()["customColor"].toBool(), "info message must be written as not custom");

		Log::Color::setThemeMode(Log::ThemeMode::Light);
		Log::Message loaded;
		TEST_ASSERT(loaded.fromJson(json));
		TEST_ASSERT_M(sameRGB(loaded.getColor(), Log::Message::getLevelColor(Log::Level::info)),
			"loaded info must use the reader's level color, got " + loaded.getColor().getRGBStr());
		Log::Color::setThemeMode(mode);
	}

	TEST_FUNCTION(customColor_isKept)
	{
		TEST_START;
		const Log::Color own(12, 34, 56);
		Log::Message loaded;
		TEST_ASSERT(loaded.fromJson(Log::Message("hi", Log::Level::warning, own).toJson()));
		TEST_ASSERT_M(sameRGB(loaded.getColor(), own), "custom color must survive, got " + loaded.getColor().getRGBStr());
	}

	// Files written before the flag existed.
	TEST_FUNCTION(legacyFile_stockColorIsNotCustom)
	{
		TEST_START;
		auto legacy = [](const char* color) {
			QJsonObject o;
			o["id"] = 0;
			o["level"] = (int)Log::Level::info;
			o["text"] = "old";
			o["color"] = color;
			o["dateTime"] = 0.0;
			return QJsonValue(o);
		};
		const Log::ThemeMode mode = Log::Color::getThemeMode();
		Log::Color::setThemeMode(Log::ThemeMode::Light);	// stock dark white != reader's info color
		Log::Message stock, own;
		TEST_ASSERT(stock.fromJson(legacy(Log::Colors::white.getRGBStr().c_str())));
		TEST_ASSERT(own.fromJson(legacy("#0C2238")));
		TEST_ASSERT_M(sameRGB(stock.getColor(), Log::Message::getLevelColor(Log::Level::info)),
			"stock dark info color in an old file must not be pinned");
		TEST_ASSERT_M(sameRGB(own.getColor(), Log::Color(12, 34, 56)),
			"non-stock color in an old file must stay custom, got " + own.getColor().getRGBStr());
		Log::Color::setThemeMode(mode);
	}
};
