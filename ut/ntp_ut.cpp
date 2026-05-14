#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// NTP epoch offset: Jan 1 1900 to Jan 1 1970 = 2,208,988,800 seconds
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// getUnixEpoch must subtract the 70-year offset from the NTP seconds field.
// A wrong/empty implementation returns garbage instead of the correct timestamp.
TEST(NTP_UT, GetUnixEpoch_KnownValue)
{
	// NTP timestamp for Unix epoch 0 (Jan 1 1970 00:00:00 UTC)
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

TEST(NTP_UT, GetUnixEpoch_NonZero)
{
	// NTP seconds for Unix timestamp 1000000000 (Sep 9 2001 01:46:40 UTC)
	uint32_t ntpSeconds = NTP_UNIX_OFFSET + 1000000000UL;
	uint32_t ntpTime[2] = { ntpSeconds, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)1000000000, ntp.getUnixEpoch());
}

// getNTPTime must populate the output array; an empty implementation leaves it untouched.
TEST(NTP_UT, GetNTPTime_KnownValue)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	uint32_t ntpOut[2] = { 0xDEADBEEF, 0xDEADBEEF };
	ntp.getNTPTime((time_t)0, ntpOut);
	EXPECT_EQ(NTP_UNIX_OFFSET, ntpOut[0]);
	EXPECT_EQ(0U, ntpOut[1]);
}

TEST(NTP_UT, GetNTPTime_NonZero)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	uint32_t ntpOut[2] = { 0, 0 };
	ntp.getNTPTime((time_t)1000000000, ntpOut);
	EXPECT_EQ(NTP_UNIX_OFFSET + 1000000000UL, ntpOut[0]);
	EXPECT_EQ(0U, ntpOut[1]);
}

// Round-trip: NTP -> Unix -> NTP must be lossless (for second-level precision).
TEST(NTP_UT, RoundTrip)
{
	uint32_t ntpIn[2] = { NTP_UNIX_OFFSET + 1234567890UL, 0 };
	NTP ntp(ntpIn);

	time_t unix = ntp.getUnixEpoch();
	EXPECT_EQ((time_t)1234567890, unix);

	uint32_t ntpOut[2] = { 0, 0 };
	ntp.getNTPTime(unix, ntpOut);
	EXPECT_EQ(ntpIn[0], ntpOut[0]);
	EXPECT_EQ(0U, ntpOut[1]);
}