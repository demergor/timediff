CLI tool to quickly tell the time difference between now (or any other specified time) to the next occurrence of another time

**Usage:** timediff [-<s|m|h>] <hour[:minute:second]> [<hour[:minute:second]>]

"-<s|m|h>": 
- represents flags to specify whether the result should be in seconds/minutes/hours
- omission results in the following output format: "<x>h <y>m <z>s"

"<hour[:minute:second]>":
- the first number is always interpreted as the hour
- delimiters can be any non-numeric characters
    - ***Valid* examples for the representation of 13h 25m 45s as a time:**
    - 13:25:45
    - 13a25a45
    - 13atnhs25:45

**Behavioural notes:**
- omission of the second time parameter results in the difference being calculated between the current time and the other time parameter
- the second time is always interpreted as the *next* occurrence of that time
    - result: if the second time parameter is strictly less than the first time parameter, the time difference up to the second time parameter **on the following day** is calculated
