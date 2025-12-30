ALRIGHT THIS DOCUMENT IS FOR MYSELF

I WANNA EXPLAIN MYSELF THE LOGIC SO YEAH

WE GET THE TIMESTAMP AT FRAMESTART
AND WE GET IT AGAIN AT FRAME END
IT TELLS HOW MANY CPU TICKS HAVE PASSED IF WE JUST SUBTRACT EM, EASY?


THEN PerfFreq TELLS TICKS IN ONE SECOND
se divide and we get the no of seconds that have PASSED
and then we multiply it all by 1000 to get our result in ms

FINALLY THIS TELLS US HOW LONG ONE FRAME TOOK IN MS

eg: gpt told that 60 fps = 16.67 ms per frame and 30 fps is 33.33 ms per frame
sooo we can know that fps = 1000/frametime we got in ms

YEP TASK 1 DONE

then we have our RING BUFFERRRR 
we got a double array called FRAMETIMES with the limit of max frames that we declared 120, ofc for cheap mem
if we pushed new data, iat will be a ton of mem, and shfiiting arrays would be SUPER SLOW AND MEMORY EXTENSIVE, so we use THIS

we insert it normally with frameTimes[frameIndex] = frameTime we got in ms 
then OUR INDEX, frameIndex = (frameIndex + 1) % MAX_FRAMES;
IT OVERWRITES THE  OLDEST FRAME WE JUST GOT, OVERWRITES THE OLD FRAME ( I STILL DIDN'T GET MUCH BUT ANYWAYS )




now time for the graph thing
we got an offset called i 
and we used "idx" to get the latest ONE
so it's like, old, then a bit newer, then new, newer, newest
it THEN FEELS LIKE SCROLLING EVEN THOUGH IT... IS.... NOT

then we get our barHeight, that's ez
then we clamp it, so it doesn't overflow, ezz
 then we have some color conditions, ez
 and we alos have avg frames, not EXACT FRAMES, 
