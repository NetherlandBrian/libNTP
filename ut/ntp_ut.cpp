#include "ntp.h"
#include <gmock/gmock.h>
#include <ctime>
#include <iostream>

using std::cout;
using std::endl;

// NTP epoch (Jan 1 1900) as Unix time is negative; Unix epoch (Jan 1 1970) as
// NTP seconds is the 70-year offset: 2,208,988,800.
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// getUnixEpoch() must subtract the 70-year NTP->Unix offset.
// Using the NTP representation of the Unix epoch itself (ntpTime[0] ==
// NTP_UNIX_OFFSET, ntpTime[1] == 0) must yield time_t 0.
TEST(NTP_UT, GetUnixEpoch_AtUnixEpoch)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(static_cast<time_t>(0), ntp.getUnixEpoch());
}

// A known NTP timestamp: 2024-01-01 00:00:00 UTC.
// Unix time for that moment: 1704067200.
// NTP time: 1704067200 + 2208988800 = 3913056000.
TEST(NTP_UT, GetUnixEpoch_KnownTimestamp)
{
	const time_t expected_unix = 1704067200;
	const uint32_t ntp_seconds = static_cast<uint32_t>(expected_unix) + NTP_UNIX_OFFSET;
	uint32_t ntpTime[2] = { ntp_seconds, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(expected_unix, ntp.getUnixEpoch());
}

// getNTPTime() must add the 70-year offset and populate ntpTime[0].
// Converting Unix epoch 0 must yield ntpTime[0] == NTP_UNIX_OFFSET.
TEST(NTP_UT, GetNTPTime_AtUnixEpoch)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	uint32_t ntpTime[2] = { 0, 0 };
	ntp.getNTPTime(static_cast<time_t>(0), ntpTime);
	EXPECT_EQ(NTP_UNIX_OFFSET, ntpTime[0]);
}

// getNTPTime() must populate ntpTime[0] for a known Unix timestamp.
TEST(NTP_UT, GetNTPTime_KnownTimestamp)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	const time_t unix_time = 1704067200;
	uint32_t ntpTime[2] = { 0, 0 };
	ntp.getNTPTime(unix_time, ntpTime);
	const uint32_t expected_ntp = static_cast<uint32_t>(unix_time) + NTP_UNIX_OFFSET;
	EXPECT_EQ(expected_ntp, ntpTime[0]);
}

// Round-trip: NTP -> Unix -> NTP must be an identity (for whole-second values).
TEST(NTP_UT, RoundTrip_NTPToUnixToNTP)
{
	const uint32_t original_ntp_seconds = 3913056000U; // 2024-01-01 00:00:00 UTC
	uint32_t ntpTime[2] = { original_ntp_seconds, 0 };
	NTP ntp(ntpTime);

	time_t unix = ntp.getUnixEpoch();

	uint32_t recovered[2] = { 0, 0 };
	ntp.getNTPTime(unix, recovered);
	EXPECT_EQ(original_ntp_seconds, recovered[0]);
}

// Round-trip: Unix -> NTP -> Unix must be an identity.
TEST(NTP_UT, RoundTrip_UnixToNTPToUnix)
{
	const time_t original_unix = 1704067200;
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	uint32_t ntpTime[2] = { 0, 0 };
	ntp.getNTPTime(original_unix, ntpTime);

	NTP ntp2(ntpTime);
	EXPECT_EQ(original_unix, ntp2.getUnixEpoch());
}
