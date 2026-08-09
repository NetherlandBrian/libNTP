#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// getUnixEpoch: NTP seconds since 1900 -> Unix seconds since 1970
TEST(NTP_UT, GetUnixEpoch_KnownValue)
{
	// NTP timestamp for Unix epoch (Jan 1, 1970 00:00:00) is exactly NTP_UNIX_OFFSET
	uint32_t ntpTime[2] = {NTP_UNIX_OFFSET, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(0));
}

TEST(NTP_UT, GetUnixEpoch_PositiveOffset)
{
	// 1 second after Unix epoch
	uint32_t ntpTime[2] = {NTP_UNIX_OFFSET + 1, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(1));
}

TEST(NTP_UT, GetUnixEpoch_LargeValue)
{
	// Unix time 1000000000 (September 9, 2001)
	uint32_t ntpTime[2] = {NTP_UNIX_OFFSET + 1000000000UL, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(1000000000));
}

// getNTPTime: Unix seconds since 1970 -> NTP seconds since 1900
TEST(NTP_UT, GetNTPTime_UnixEpoch)
{
	uint32_t ntpTime[2] = {0, 0};
	NTP ntp(ntpTime);
	uint32_t result[2] = {0, 0};
	ntp.getNTPTime(static_cast<time_t>(0), result);
	EXPECT_EQ(result[0], NTP_UNIX_OFFSET);
	EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

TEST(NTP_UT, GetNTPTime_PositiveUnix)
{
	uint32_t ntpTime[2] = {0, 0};
	NTP ntp(ntpTime);
	uint32_t result[2] = {0, 0};
	ntp.getNTPTime(static_cast<time_t>(1000000000), result);
	EXPECT_EQ(result[0], NTP_UNIX_OFFSET + 1000000000UL);
	EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

// Round-trip: NTP -> Unix -> NTP must yield the original NTP seconds
TEST(NTP_UT, RoundTrip_NTPToUnixToNTP)
{
	uint32_t original[2] = {NTP_UNIX_OFFSET + 500000000UL, 0};
	NTP ntp(original);
	time_t unix = ntp.getUnixEpoch();
	uint32_t result[2] = {0, 0};
	ntp.getNTPTime(unix, result);
	EXPECT_EQ(result[0], original[0]);
	EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}