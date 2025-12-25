if [ $1 == "-run" ]; then

	gcc main.c -o main -I./src/ -L./ -lico 

	./main

fi















































# elif [ $1 == "-build-gdk" ]; then

# 	cd gdk-pixbuf

# 	rm -rf build-gnu
# 	mkdir build-gnu
# 	meson setup build-gnu \
# 		--prefix="$(pwd)/build-gnu/install" \
# 		--buildtype=release \
# 		\
# 		-Dgtk_doc=false \
# 		-Dintrospection=disabled \
# 		-Dinstalled_tests=false \
#         -Dman=false \
#         -Dglycin=disabled

# 	meson compile -C build-gnu
# 	meson install -C build-gnu

# 	echo "gdk-pixbuf (meson) build finished"
