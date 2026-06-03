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

// NTP epoch is Jan 1 1900; Unix epoch is Jan 1 1970.
// The fixed offset between the two epochs is 70 years = 2208988800 seconds
// (17 leap years between 1900–1970 inclusive: 1904,1908,...,1968).
static const uint32_t NTP_UNIX_EPOCH_OFFSET = 2208988800UL;

time_t NTP::getUnixEpoch() const
{
    return (time_t)(_ntpTime[0] - NTP_UNIX_EPOCH_OFFSET);
}

void NTP::getNTPTime(time_t t, uint32_t ntpTime[2]) const
{
    ntpTime[0] = (uint32_t)(t + NTP_UNIX_EPOCH_OFFSET);
    ntpTime[1] = 0;
}
