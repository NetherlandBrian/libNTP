#include "ntp.h"
#include <time.h>

// Seconds between the NTP epoch (Jan 1, 1900) and the Unix epoch (Jan 1, 1970).
// 70 years = 25,567 days (17 leap years + 53 regular years) * 86400 s/day.
static const uint64_t NTP_UNIX_DELTA = 2208988800ULL;

NTP::NTP(uint32_t ntpTime[2])
{
	_ntpTime[0] = ntpTime[0];
	_ntpTime[1] = ntpTime[1];
}

NTP::~NTP()
{

}

time_t NTP::getUnixEpoch() const
{
	return (time_t)((int64_t)_ntpTime[0] - (int64_t)NTP_UNIX_DELTA);
}

void NTP::getNTPTime(time_t unixTime, uint32_t ntpTime[2]) const
{
	ntpTime[0] = (uint32_t)((int64_t)unixTime + (int64_t)NTP_UNIX_DELTA);
	ntpTime[1] = 0;
}
