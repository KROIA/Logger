#include <QCoreApplication>
#include <iostream>
#include "Logger.h"
#include "tests.h"

// Instantiate Tests here:
TEST_INSTANTIATE(TST_consoleAppTheme);

// Deliberately a plain QCoreApplication (no QApplication/QGuiApplication):
// ExampleTest owns a QApplication and cannot cover the console-app paths.
int main(int argc, char* argv[])
{
	QCoreApplication app(argc, argv);

	Log::LibraryInfo::printInfo();

	std::cout << "Running "<< UnitTest::Test::getTests().size() << " tests...\n";
	UnitTest::Test::TestResults results;
	UnitTest::Test::runAllTests(results);
	UnitTest::Test::printResults(results);

	return results.getSuccess();
}
