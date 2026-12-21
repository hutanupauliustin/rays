# Define the link target
linkTarget = MERGI

# Define the libraries 
LIBS = -lSDL2

# Define any flags
CFLAGS = -std=c++17 -Ofast

# Define the object files that we use 

objects   = main.o \
			app.o  \
			$(patsubst %.cpp,%.o, $(wildcard ./RayTracer/*.cpp))

# Define the rebuildables 

rebuildables = $(objects) $(linkTarget)

# Rule to peform the build

$(linkTarget): $(objects) 
	g++ -g -o $(linkTarget) $(objects) $(LIBS) $(CFLAGS)

# Rule to create the object files <-- is runned first 
%.o: %.cpp
	g++ -o $@ -c $< $(CFLAGS)

.PHONY: clean
clean:
	rm -f $(rebuildables)