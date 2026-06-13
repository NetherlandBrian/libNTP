#include "ntp.h"
#include <time.h>

// Seconds between NTP epoch (Jan 1, 1900) and Unix epoch (Jan 1, 1970).
// 70 years: 17 leap years * 366 days + 53 regular years * 365 days = 25567 days
// 25567 * 86400 = 2208988800
static const uint32_t NTP_UNIX_EPOCH_OFFSET = 2208988800UL;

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
	return (time_t)(_ntpTime[0] - NTP_UNIX_EPOCH_OFFSET);
}

void NTP::getNTPTime(time_t unixTime, uint32_t ntpTime[2]) const
{
	ntpTime[0] = (uint32_t)(unixTime + NTP_UNIX_EPOCH_OFFSET);
	ntpTime[1] = 0;
}
