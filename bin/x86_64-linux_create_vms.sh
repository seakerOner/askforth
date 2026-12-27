# run it from root of project

# executable with just native words
cp ./build/x86-64-linux/askforth ./bin/x86_64linux_askf

# base build
./bin/x86_64linux_askf -i ./bin/basebuild.fs
mv ./bin/askforth_base ./bin/x86_64linux_askfbase
chmod +x ./bin/x86_64linux_askfbase

# full build
./bin/x86_64linux_askf -i ./bin/fullbuild.fs
mv ./bin/askforth_full ./bin/x86_64linux_askffull
chmod +x ./bin/x86_64linux_askffull

echo "Binaries can be found at: {Project}/bin/"
