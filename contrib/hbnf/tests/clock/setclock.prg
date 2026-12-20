/* Linux / GNU ld test. Link clock_mock.c and hbnf with
 * -ldflag=-Wl,--wrap=clock_gettime -ldflag=-Wl,--wrap=clock_settime.
 * Run with TZ=UTC or TZ=America/Sao_Paulo.
 */
PROCEDURE Main()
   LOCAL cDate := iif( hb_GetEnv( "TZ" ) == "America/Sao_Paulo", ;
                        "2027-03-01 09:34:56.123", "2027-03-01 12:34:56.123" )
   LOCAL cTime := iif( hb_GetEnv( "TZ" ) == "America/Sao_Paulo", ;
                        "2026-12-20 14:20:30.125", "2026-12-20 14:20:30.125" )
   Check( FT_SETDATE( SToD( "20270301" ) ) .AND. NF_TEST_CLOCK_RESULT() == cDate, "date" )
   Check( FT_SETTIME( "14:20:30.125" ) .AND. NF_TEST_CLOCK_RESULT() == cTime, "time" )
   Check( ! FT_SETTIME( "25:00:00" ) .AND. NF_TEST_CLOCK_CALLS() == 2, "invalid time" )
   Check( ! FT_SETDATE( SToD( "" ) ) .AND. NF_TEST_CLOCK_CALLS() == 2, "empty date" )
   ? "OK"
RETURN

STATIC PROCEDURE Check( lOK, cName )
   IF ! lOK
      ? "FAIL", cName
      ErrorLevel( 1 )
      QUIT
   ENDIF
RETURN
