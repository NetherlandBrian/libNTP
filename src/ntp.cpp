#include "ntp.h"
#include <time.h>
#include <arpa/inet.h>

// Seconds between NTP epoch (Jan 1, 1900) and Unix epoch (Jan 1, 1970): 70 years.
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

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
	return (time_t)(ntohl(_ntpTime[0]) - NTP_UNIX_OFFSET);
}

void NTP::getNTPTime(time_t t, uint32_t ntpTime[2]) const
{
	ntpTime[0] = htonl((uint32_t)t + NTP_UNIX_OFFSET);
	ntpTime[1] = 0;
}
