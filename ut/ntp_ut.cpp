#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// Seconds between NTP epoch (Jan 1, 1900) and Unix epoch (Jan 1, 1970).
static const uint32_t NTP_UNIX_DELTA = 2208988800UL;

// NTP seconds corresponding to 2000-01-01 00:00:00 UTC (a known reference).
// Unix time for 2000-01-01 00:00:00 UTC = 946684800.
static const uint32_t NTP_Y2K = NTP_UNIX_DELTA + 946684800UL;

TEST(NTP_UT, UnixEpochOrigin)
{
	// NTP timestamp where seconds == NTP_UNIX_DELTA maps to Unix epoch 0.
	uint32_t ntpTime[2] = { NTP_UNIX_DELTA, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

TEST(NTP_UT, KnownReferencePoint_Y2K)
{
	// 2000-01-01 00:00:00 UTC: Unix time 946684800.
	uint32_t ntpTime[2] = { NTP_Y2K, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)946684800, ntp.getUnixEpoch());
}

TEST(NTP_UT, RoundTrip_UnixToNTPToUnix)
{
	// Convert a Unix timestamp to NTP and back; result must be lossless.
	time_t original = 946684800; // 2000-01-01 00:00:00 UTC
	uint32_t ntpBuf[2] = { 0, 0 };

	uint32_t seed[2] = { NTP_UNIX_DELTA, 0 };
	NTP ntp(seed);
	ntp.getNTPTime(original, ntpBuf);

	EXPECT_EQ(NTP_Y2K, ntpBuf[0]);

	NTP ntp2(ntpBuf);
	EXPECT_EQ(original, ntp2.getUnixEpoch());
}

TEST(NTP_UT, GetNTPTime_SetsSeconds)
{
	// getNTPTime must populate ntpTime[0] with the correct NTP seconds value.
	uint32_t seed[2] = { NTP_UNIX_DELTA, 0 };
	NTP ntp(seed);

	uint32_t ntpOut[2] = { 0xDEADBEEF, 0xDEADBEEF }; // poison values
	ntp.getNTPTime((time_t)0, ntpOut);

	EXPECT_EQ(NTP_UNIX_DELTA, ntpOut[0]);
	EXPECT_EQ((uint32_t)0, ntpOut[1]);
}

TEST(NTP_UT, CurrentTimeSanityCheck)
{
	// Sanity: current time parsed through NTP must be after year 2000.
	time_t now = time(NULL);
	uint32_t ntpBuf[2] = { 0, 0 };

	uint32_t seed[2] = { NTP_UNIX_DELTA, 0 };
	NTP ntp(seed);
	ntp.getNTPTime(now, ntpBuf);

	NTP ntp2(ntpBuf);
	time_t recovered = ntp2.getUnixEpoch();

	cout << "Time now = " << now << ", recovered = " << recovered << endl;
	EXPECT_GT(recovered, (time_t)946684800); // after 2000-01-01
}
