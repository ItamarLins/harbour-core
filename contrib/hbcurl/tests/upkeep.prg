#require "hbcurl"

PROCEDURE Main()
   LOCAL hCurl, nResult
   curl_global_init()
   hCurl := curl_easy_init()
   IF hCurl == NIL
      ? "curl_easy_init failed"
      ErrorLevel( 1 )
   ELSE
      nResult := curl_easy_upkeep( hCurl )
      ? "curl_easy_upkeep:", nResult
      curl_easy_cleanup( hCurl )
   ENDIF
   curl_global_cleanup()
RETURN
