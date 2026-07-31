#include "ntp.h"
#include <time.h>

NTP::NTP(uint32_t ntpTime[2])
{
	_ntpTime[0] = ntpTime[0];
	_ntpTime[1] = ntpTime[1];
}

NTP::~NTP()
{

}

// NTP epoch is Jan 1, 1900; Unix epoch is Jan 1, 1970 — a 70-year difference.
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

time_t NTP::getUnixEpoch() const
{
	return static_cast<time_t>(_ntpTime[0] - NTP_UNIX_OFFSET);
}

void NTP::getNTPTime(time_t unixTime, uint32_t ntpTime[2]) const
{
	ntpTime[0] = static_cast<uint32_t>(unixTime) + NTP_UNIX_OFFSET;
	ntpTime[1] = 0;
}
