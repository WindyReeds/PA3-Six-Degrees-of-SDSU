cmake_minimum_required(VERSION 3.20)
project(PA3-Six-Degrees-of-SDSU)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(PA3-Six-Degrees-of-SDSU
        main.cpp
        Graph.h
        Network.h
        Network.cpp
        Node.h
        Person.h
        Queue.h)

# Copy the network files next to the program so ./network can find them.
configure_file(sdsu_network.txt sdsu_network.txt COPYONLY)
configure_file(bad_network.txt bad_network.txt COPYONLY)
configure_file(my_network.txt my_network.txt COPYONLY)
configure_file(harness_input.txt harness_input.txt COPYONLY)
