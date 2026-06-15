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

time_t NTP::getUnixEpoch() const
{
	// NTP epoch is Jan 1, 1900; Unix epoch is Jan 1, 1970.
	// The offset is exactly 70 years = 2208988800 seconds.
	const uint32_t NTP_UNIX_OFFSET = 2208988800UL;
	return static_cast<time_t>(_ntpTime[0] - NTP_UNIX_OFFSET);
}

void NTP::getNTPTime(time_t unixTime, uint32_t ntpTime[2]) const
{
	const uint32_t NTP_UNIX_OFFSET = 2208988800UL;
	ntpTime[0] = static_cast<uint32_t>(unixTime) + NTP_UNIX_OFFSET;
	ntpTime[1] = 0; // sub-second precision not representable in time_t
}
