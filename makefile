.PHONY: clean dist

dist: clean
	tar -hzcf "../yousfken_projet.tar.gz" \
		coded_str/* \
		doc/* \
		hashtable/* \
		holdall/* \
		malloccp/* \
		options/* \
		randtext/* \
		ring/* \
		vec/* \
		makefile

clean:
	$(MAKE) -C randtext clean
