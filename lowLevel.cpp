#include <unistd.h>
#include <fcntl.h>
#include <iostream>
#include <vector>

constexpr size_t BUFFER_SIZE = 4096;

void cat_fd(int fd) {
    std::vector<char> buffer(BUFFER_SIZE);
    ssize_t n;
    while ((n = read(fd, buffer.data(), buffer.size())) > 0) {
        if (write(STDOUT_FILENO, buffer.data(), n) != n) {
            perror("write");
            break;
        }
    }
    if (n < 0) perror("read");
}

int main(int argc, char** argv) {
    if (argc == 1) {
        cat_fd(STDIN_FILENO);
        return 0;
    }

    for (int i = 1; i < argc; i++) {
        int fd = (std::string(argv[i]) == "-") ? STDIN_FILENO: open(argv[i], O_RDONLY);
        if (fd < 0) {
            perror(argv[i]);
            continue;
        }
        cat_fd(fd);
        if (fd != STDIN_FILENO) close(fd);
    }
}