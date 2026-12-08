CXX      = g++
CXXFLAGS = -Wall -std=c++11
SRCS     = main.cpp cli.cpp socket.cpp tcpsocket.cpp tcpclient.cpp \
           httpmessage.cpp httprequest.cpp httpresponse.cpp \
           httpclient.cpp httpclientcli.cpp localfilestore.cpp
# Windows (MinGW): them -lws2_32
LIBS     = $(if $(OS),-lws2_32,)

httpclient: $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $(SRCS) $(LIBS)
