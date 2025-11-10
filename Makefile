CC = gcc
CFLAGS = -Wall -g
TARGET = manager
SRC = file_manager.c

all:$(TARGET)
$(TARGET):$(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

help:
	@echo"     可用命令："
	@echo"make all    -编译程序"
	@echo"make clean  -清理编译文件"
	@echo"make help   -显示帮助信息"
.PHONY:all clean help
