/* GNU linker wrappers for tests. Never changes the system clock. */
#include "hbapi.h"
#include <time.h>
#include <stdio.h>

static struct timespec s_last;
static int s_calls;

int __real_clock_gettime( clockid_t, struct timespec * );
int __wrap_clock_gettime( clockid_t id, struct timespec * ts )
{
   if( id != CLOCK_REALTIME )
      return __real_clock_gettime( id, ts );
   ts->tv_sec = 1797770096;
   ts->tv_nsec = 123000000L;
   return 0;
}

int __wrap_clock_settime( clockid_t id, const struct timespec * ts )
{
   if( id != CLOCK_REALTIME )
      return -1;
   s_last = *ts;
   ++s_calls;
   return 0;
}

HB_FUNC( NF_TEST_CLOCK_RESULT )
{
   struct tm local;
   char buf[ 64 ], date[ 40 ];
   if( ! s_calls || ! localtime_r( &s_last.tv_sec, &local ) ||
       ! strftime( date, sizeof( date ), "%Y-%m-%d %H:%M:%S", &local ) )
      hb_retc( "" );
   else
   {
      snprintf( buf, sizeof( buf ), "%s.%03ld", date, s_last.tv_nsec / 1000000L );
      hb_retc( buf );
   }
}

HB_FUNC( NF_TEST_CLOCK_CALLS )
{
   hb_retni( s_calls );
}
