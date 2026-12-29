geometry_lab_2: main.o math3d.o render.o out.o
	g++ main.o math3d.o render.o out.o -o geometry_lab_2

main.o: main.cpp render.h math3d.h out.h
	g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -c

math3d.o: math3d.cpp math3d.h
	g++ -std=c++17 -Wall -Wextra -Wpedantic math3d.cpp -c

render.o: render.cpp render.h math3d.h out.h
	g++ -std=c++17 -Wall -Wextra -Wpedantic render.cpp -c

out.o: out.cpp out.h
	g++ -std=c++17 -Wall -Wextra -Wpedantic out.cpp -c

run: geometry_lab_2
	./geometry_lab_2

animation: run
	ffmpeg -hide_banner -loglevel error -y -framerate 24 -start_number 1 -i frames/frame_%04d.pgm -loop 0 cube.gif

clean:
	rm -f main.o math3d.o render.o out.o geometry_lab_2

.PHONY: run animation clean
