#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// Seconds between NTP epoch (Jan 1, 1900) and Unix epoch (Jan 1, 1970).
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// getUnixEpoch() when NTP seconds == NTP_UNIX_OFFSET must return Unix t=0.
TEST(NTP_UT, GetUnixEpoch_AtUnixEpoch)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// getUnixEpoch() for a known Unix timestamp (1000 s past epoch).
TEST(NTP_UT, GetUnixEpoch_KnownOffset)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET + 1000, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)1000, ntp.getUnixEpoch());
}

// getNTPTime() at Unix t=0 must produce NTP seconds == NTP_UNIX_OFFSET, fraction == 0.
TEST(NTP_UT, GetNTPTime_AtUnixEpoch)
{
	uint32_t init[2] = { 0, 0 };
	NTP ntp(init);
	uint32_t ntpOut[2] = { 0xFF, 0xFF };
	ntp.getNTPTime((time_t)0, ntpOut);
	EXPECT_EQ(NTP_UNIX_OFFSET, ntpOut[0]);
	EXPECT_EQ((uint32_t)0, ntpOut[1]);
}

// getNTPTime() for a known Unix timestamp must produce the correct NTP representation.
TEST(NTP_UT, GetNTPTime_KnownOffset)
{
	uint32_t init[2] = { 0, 0 };
	NTP ntp(init);
	uint32_t ntpOut[2] = { 0, 0 };
	ntp.getNTPTime((time_t)1000, ntpOut);
	EXPECT_EQ(NTP_UNIX_OFFSET + 1000, ntpOut[0]);
	EXPECT_EQ((uint32_t)0, ntpOut[1]);
}

// Round-trip: NTP -> Unix -> NTP must be the identity.
TEST(NTP_UT, RoundTrip)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET + 86400, 0 };
	NTP ntp(ntpTime);

	time_t unix = ntp.getUnixEpoch();

	uint32_t ntpOut[2] = { 0, 0 };
	ntp.getNTPTime(unix, ntpOut);

	EXPECT_EQ(ntpTime[0], ntpOut[0]);
	EXPECT_EQ(ntpTime[1], ntpOut[1]);
}

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}