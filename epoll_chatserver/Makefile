BIN = app

$(BIN): main.o server.o
	gcc -o $@ $^

*.o: *.c server.h
	gcc -c $^

clean:
	rm $(BIN) *.o
