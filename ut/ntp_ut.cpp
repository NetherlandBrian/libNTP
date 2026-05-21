#include <gmock/gmock.h>
#include "ntp.h"
#include <ctime>

// NTP seconds for Unix time 0 (Jan 1, 1900 -> Jan 1, 1970 = 2,208,988,800 s)
static const uint32_t NTP_UNIX_DELTA = 2208988800UL;

// NTP seconds == NTP_UNIX_DELTA  =>  Unix time 0
TEST(NTP_UT, GetUnixEpoch_UnixOrigin)
{
	uint32_t ntpTime[2] = { NTP_UNIX_DELTA, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// NTP timestamp for 2000-01-01 00:00:00 UTC.
// Unix: 946684800   NTP: 946684800 + 2208988800 = 3155673600
TEST(NTP_UT, GetUnixEpoch_KnownDate_Y2K)
{
	uint32_t ntpTime[2] = { 3155673600UL, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)946684800, ntp.getUnixEpoch());
}

// getNTPTime: Unix 0  =>  ntpTime[0] == NTP_UNIX_DELTA, ntpTime[1] == 0
TEST(NTP_UT, GetNTPTime_UnixOrigin)
{
	uint32_t dummy[2] = { NTP_UNIX_DELTA, 0 };
	NTP ntp(dummy);

	uint32_t out[2] = { 0xDEADBEEF, 0xDEADBEEF };
	ntp.getNTPTime((time_t)0, out);

	EXPECT_EQ(NTP_UNIX_DELTA, out[0]);
	EXPECT_EQ(0U, out[1]);
}

// Full round-trip: NTP -> Unix -> NTP must recover the original seconds value.
TEST(NTP_UT, RoundTrip_NTPtoUnixToNTP)
{
	uint32_t ntpTime[2] = { 3155673600UL, 0 };
	NTP ntp(ntpTime);

	time_t unix = ntp.getUnixEpoch();
	uint32_t out[2] = { 0, 0 };
	ntp.getNTPTime(unix, out);

	EXPECT_EQ(ntpTime[0], out[0]);
	EXPECT_EQ(0U, out[1]);
}

// getNTPTime output must not remain at sentinel value (was a bug: empty body).
TEST(NTP_UT, GetNTPTime_OutputWritten)
{
	uint32_t ntpTime[2] = { NTP_UNIX_DELTA, 0 };
	NTP ntp(ntpTime);

	uint32_t out[2] = { 0xDEADBEEF, 0xDEADBEEF };
	ntp.getNTPTime((time_t)946684800, out);

	EXPECT_EQ(3155673600UL, out[0]);
	EXPECT_EQ(0U, out[1]);
}