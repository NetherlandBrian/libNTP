#include "ntp.h"
#include <time.h>
#include <arpa/inet.h>

// Seconds between NTP epoch (Jan 1, 1900) and Unix epoch (Jan 1, 1970)
static const uint32_t NTP_TO_UNIX_OFFSET = 2208988800UL;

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
	// NTP seconds field is in network byte order (big-endian)
	uint32_t ntpSeconds = ntohl(_ntpTime[0]);
	return (time_t)(ntpSeconds - NTP_TO_UNIX_OFFSET);
}

void NTP::getNTPTime(time_t unixTime, uint32_t ntpTime[2]) const
{
	// Store NTP seconds in network byte order (big-endian)
	ntpTime[0] = htonl((uint32_t)((uint32_t)unixTime + NTP_TO_UNIX_OFFSET));
	ntpTime[1] = 0;
}
