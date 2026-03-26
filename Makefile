make:
	gcc -Wall -I/usr/include/postgresql/16/server -Os -shared testp.c -fPIC -o testp.so

clean:
	rm *.so

out:
	strip -sx testp.so
	cat testp.so | xxd -ps | tr -d "\n" > 1.txt
	python3 postgresql_udf_help.py 1.txt > sqlcmd.txt