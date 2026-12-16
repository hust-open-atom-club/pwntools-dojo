#include <elf.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void print_flag()
{
	char *p;
	FILE *fp;
	char flag[100];

	fp = fopen("/flag", "r");
	if (!fp) {
		perror("[-] fopen failed");
		return;
	}

	p = fgets(flag, sizeof(flag), fp);
	if (!p) {
		if (ferror(fp)) {
			perror("[-] fgets failed");
		}
		fclose(fp);
		return;
	}

	printf("%s", flag);

	fclose(fp);
}

/* 从本程序的 ELF 文件头读取 e_entry，与 pwntools 的 elf.entry 一致 */
static unsigned long elf_entry_of_self(void)
{
	int fd = open("/proc/self/exe", O_RDONLY);
	unsigned char ident[EI_NIDENT];
	unsigned long entry = 0;

	if (fd < 0) {
		perror("[-] open /proc/self/exe failed");
		return 0;
	}

	if (read(fd, ident, sizeof(ident)) != (ssize_t)sizeof(ident) ||
	    ident[EI_MAG0] != ELFMAG0 || ident[EI_MAG1] != ELFMAG1 ||
	    ident[EI_MAG2] != ELFMAG2 || ident[EI_MAG3] != ELFMAG3) {
		fprintf(stderr, "[-] not an ELF file\n");
		close(fd);
		return 0;
	}

	if (ident[EI_CLASS] == ELFCLASS64) {
		Elf64_Ehdr ehdr;
		if (lseek(fd, 0, SEEK_SET) == 0 &&
		    read(fd, &ehdr, sizeof(ehdr)) == (ssize_t)sizeof(ehdr)) {
			entry = (unsigned long)ehdr.e_entry;
		}
	} else if (ident[EI_CLASS] == ELFCLASS32) {
		Elf32_Ehdr ehdr;
		if (lseek(fd, 0, SEEK_SET) == 0 &&
		    read(fd, &ehdr, sizeof(ehdr)) == (ssize_t)sizeof(ehdr)) {
			entry = (unsigned long)ehdr.e_entry;
		}
	}

	close(fd);
	return entry;
}

int main() {
    unsigned long entry;
    printf("Enter the entry point address (hex): ");
    scanf("%lx", &entry);
    if (entry != 0 && entry == elf_entry_of_self()) {
        print_flag();
    }
    return 0;
}
