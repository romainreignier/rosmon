// Unit tests for node output

#include <catch_ros/catch.hpp>

#include "../../src/launch/launch_config.h"
#include "../../src/fd_watcher.h"
#include "../../src/monitor/node_monitor.h"
#include "../../src/monitor/monitor.h"

TEST_CASE("output", "[output]")
{
		rosmon::launch::LaunchConfig::Ptr config(new rosmon::launch::LaunchConfig);
		config->parseString(R"EOF(
				<launch>
						<node name="test_output" pkg="rosmon_core" type="printer.py" />
				</launch>
		)EOF");

		config->evaluateParameters();

		int dummyArgc = 1;
		const char* dummyArgv[] = {"test"};
		ros::init(dummyArgc, (char**)dummyArgv, "rosmon_test_output", ros::init_options::AnonymousName);

		rosmon::FDWatcher::Ptr watcher(new rosmon::FDWatcher);
		rosmon::monitor::Monitor monitor(config, watcher);

		std::vector<std::string> logEntries;
		monitor.logMessageSignal.connect([&logEntries](const rosmon::LogEvent& event)
		{
				logEntries.push_back(event.message);
		});

		monitor.start();
		watcher->wait(ros::WallDuration{1.0});
		monitor.shutdown();
		monitor.allShutdown();

		for(const auto& entry : logEntries)
		{
				if (entry.find("test_string_printed") != std::string::npos) {
						CHECK(entry == "test_string_printed\n");
				}
		}
}
