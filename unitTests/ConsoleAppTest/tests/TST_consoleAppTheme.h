#pragma once

#include "UnitTest.h"
#include "Logger.h"
#include <QCoreApplication>

// LG-2 / GitHub #1: isDarkTheme() and setThemeMode() crashed when the app
// object is a plain QCoreApplication in a QT_WIDGETS_LIB build (no palette).
class TST_consoleAppTheme : public UnitTest::Test
{
	TEST_CLASS(TST_consoleAppTheme)
public:
	TST_consoleAppTheme()
		: Test("TST_consoleAppTheme")
	{
		ADD_TEST(TST_consoleAppTheme::autoMode_isDark);
		ADD_TEST(TST_consoleAppTheme::setThemeMode_followed);
		ADD_TEST(TST_consoleAppTheme::loggerBackgroundColor_noCrash);
	}

private:

	// Restores the global theme mode so test order cannot leak.
	class ThemeGuard
	{
	public:
		ThemeGuard() : m_mode(Log::Color::getThemeMode()) {}
		~ThemeGuard() { Log::Color::setThemeMode(m_mode); }
	private:
		Log::ThemeMode m_mode;
	};

	TEST_FUNCTION(autoMode_isDark)
	{
		TEST_START;
		ThemeGuard guard;
		TEST_ASSERT_M(QCoreApplication::instance() != nullptr, "needs a QCoreApplication");
		Log::Color::setThemeMode(Log::ThemeMode::Auto);
		TEST_ASSERT_M(Log::Color::isDarkTheme(), "Auto without a GUI app keeps the historic dark rendering");
	}

	TEST_FUNCTION(setThemeMode_followed)
	{
		TEST_START;
		ThemeGuard guard;
		Log::Color::setThemeMode(Log::ThemeMode::Auto);
		Log::Color::setThemeMode(Log::ThemeMode::Light);
		TEST_ASSERT_M(!Log::Color::isDarkTheme(), "Light must not be dark");
		TEST_ASSERT(Log::Color::getThemeMode() == Log::ThemeMode::Light);
		Log::Color::setThemeMode(Log::ThemeMode::Dark);
		TEST_ASSERT_M(Log::Color::isDarkTheme(), "Dark must be dark");
		Log::Color::setThemeMode(Log::ThemeMode::Auto);
		TEST_ASSERT_M(Log::Color::isDarkTheme(), "Back to Auto is dark again");
	}

	TEST_FUNCTION(loggerBackgroundColor_noCrash)
	{
		TEST_START;
		ThemeGuard guard;
		Log::Color::setThemeMode(Log::ThemeMode::Auto);
		Log::Color c = Log::Color::loggerBackgroundColor(Log::Colors::red);
		TEST_ASSERT(c.getRed() >= 0);
		Log::Color::setThemeMode(Log::ThemeMode::Light);
		c = Log::Color::loggerBackgroundColor(Log::Colors::red);
		TEST_ASSERT(c.getRed() >= 0);
	}
};
