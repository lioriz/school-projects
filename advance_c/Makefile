libs:
	make -C loger $@
	make -C double_link $@
	make -C vector $@
	make -C heap $@
	make -C executor $@
	gcc -shared loger/log.c loger/config.c loger/logFile.c loger/loggerTimeString.c \
	vector/Vector.c \
	heap/Heap.c \
	double_link/list.c double_link/list_func.c \
	-I../include/ -fPIC -o ../LIB/libADS.so
	gcc -shared executor/executor.c executor/executeTime.c executor/task.c executor/priorityQueue.c \
	-I../include/ -fPIC -o ../LIB/libexe.so

clean:
	make -C loger $@
	make -C double_link $@
	make -C vector $@
	make -C heap $@
	make -C executor $@
	


