proj6: proj6.o base64.o passserver.o 
	g++ -o proj6 -std=c++11 proj6.o base64.o passserver.o
proj6.o: proj6.cpp 
	g++ -c -std=c++11 proj6.cpp
passserver.o: passserver.h passserver.cpp
	g++ -c -std=c++11 passserver.h
	g++ -c -std=c++11 passserver.cpp
base64.o: base64.h base64.cpp
	g++ -c -std=c++11 base64.h
	g++ -c -std=c++11 base64.cpp
clean:
	-rm *.o
	-rm *.gch
	-rm main
	-rm proj6



