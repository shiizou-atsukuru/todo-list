FROM alpine:latest

# Added cmake and git!
RUN apk add --no-cache g++ make cmake git nlohmann-json

WORKDIR /app
COPY . .

# CMake build process
RUN cmake -B build
RUN cmake --build build

# The executable is now generated inside the build/ folder
CMD ["./build/taskmanager"]