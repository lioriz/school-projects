all:
	make -C ../../advance_c
	make -C Reader
	make -C concurrent_hash
	make -C Agregator
	make -C UI 
	make -C Insight

libs:
	make -C Reader $@
	make -C Agregator $@
	make -C Insight $@
	make -C concurrent_hash $@
	make -C UI $@

clean:
	make -C Reader $@
	make -C Agregator $@
	make -C Insight $@
	make -C concurrent_hash $@
	make -C UI $@
	make -C ../../advance_c $@

runIns:
	make -C Insight run
	


