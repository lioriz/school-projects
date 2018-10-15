



clean:
	make -C loger $@
	make -C vector $@
	make -C heap $@
	make -C executor $@
	


libs:
	make -C loger $@
	make -C vector $@
	make -C heap $@
	make -C executor $@
	gcc -shared loger/log.c loger/config.c loger/logFile.c loger/timeString.c \
	vector/Vector.c \
	heap/Heap.c \
	executor/executor.c executor/executeTime.c executor/task.c executor/priorityQueue.c -I../include/ -fPIC -o ../LIB/libADS.so
