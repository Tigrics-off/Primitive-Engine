#pragma once
#include <chrono>
#include <utils/debug.hpp>

namespace jokes
{
	inline void date()
	{
		std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
		tm ld{};

#ifdef _WIN32 
		localtime_s(&ld, &now);
#else
		localtime_r(&now, &ld);
#endif

		uint32_t code = ld.tm_mday * 100 + (ld.tm_mon+1);
		switch (code)
		{
			case 3110:
				debug::info("Happy Halloween");
				break;
			case 3112:
				debug::info("Happy New Year");
				break;
			case 2412:
				debug::info("Merry Christmas");
				break;
			case 803:
				debug::info("Congratulate your mom");
				break;
			case 104:
				debug::warn("behind you");
				break;
		}
		if (ld.tm_mday == 13 && ld.tm_wday == 5)
		{
			debug::warn("Jason is coming");
		}
	}
}