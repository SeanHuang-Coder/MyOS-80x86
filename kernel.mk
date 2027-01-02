# 存放所有的目标文件，  需要注意目标文件放置顺序是调用在前，被调用在后
target=${KERNEL_DIR}/main.o ${LIB_KERNEL_DIR}/print.o ${KERNEL_DIR}/interrupt.o \
		${KERNEL_DIR}/init.o ${KERNEL_DIR}/kernel.o ${DEVICE_DIR}/timer.o \
		${KERNEL_DIR}/debug.o ${LIB_DIR}/string.o ${LIB_KERNEL_DIR}/bitmap.o \
		${KERNEL_DIR}/memory.o ${THREAD_DIR}/thread.o ${LIB_KERNEL_DIR}/list.o

# 存放所有的头文件
INCLUDE_FLAGS = -I ${KERNEL_DIR} -I ${LIB_KERNEL_DIR} -I ${LIB_DIR} \
				-I ${DEVICE_DIR} -I ${LIB_USER_DIR} -I ${THREAD_DIR}

# 不需要栈保护和内置函数
CFLAGS = -m32 -fno-stack-protector -fno-builtin -fno-pic -std=gnu99


compileKernel: ${target}
	ld -m elf_i386  ${target} -e main -Ttext 0xC0001500 -o ${BIN_DIR}/kernel.bin

${KERNEL_DIR}/%.o: ${KERNEL_DIR}/%.c
	gcc ${CFLAGS} -c $< ${INCLUDE_FLAGS} -o $@

${LIB_KERNEL_DIR}/%.o: ${LIB_KERNEL_DIR}/%.S
	nasm -f elf32 $< -o $@

${LIB_KERNEL_DIR}/%.o: ${LIB_KERNEL_DIR}/%.c
	gcc ${CFLAGS} -c $< ${INCLUDE_FLAGS} -o $@

${KERNEL_DIR}/%.o: ${KERNEL_DIR}/%.S
	nasm -f elf32 $< -o $@

${DEVICE_DIR}/%.o: ${DEVICE_DIR}/%.c
	gcc ${CFLAGS} -c $< ${INCLUDE_FLAGS} -o $@

${LIB_DIR}/%.o: ${LIB_DIR}/%.c
	gcc ${CFLAGS} -c $< ${INCLUDE_FLAGS} -o $@

${THREAD_DIR}/%.o: ${THREAD_DIR}/%.c
	gcc ${CFLAGS} -c $< ${INCLUDE_FLAGS} -o $@
