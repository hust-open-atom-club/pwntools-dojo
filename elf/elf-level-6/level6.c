#include <elf.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

/* 从本程序 ELF 节区表读取 .text 的 sh_addr，与 pwntools 的
 * elf.get_section_by_name(".text").header.sh_addr 一致 */
static unsigned long elf_text_addr_of_self(void)
{
	int fd = open("/proc/self/exe", O_RDONLY);
	unsigned char ident[EI_NIDENT];
	unsigned long addr = 0;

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
		    read(fd, &ehdr, sizeof(ehdr)) == (ssize_t)sizeof(ehdr) &&
		    ehdr.e_shoff != 0 && ehdr.e_shnum > 0 &&
		    ehdr.e_shstrndx < ehdr.e_shnum &&
		    (size_t)ehdr.e_shentsize == sizeof(Elf64_Shdr)) {
			size_t size = (size_t)ehdr.e_shnum * sizeof(Elf64_Shdr);
			Elf64_Shdr *shdrs = malloc(size);
			if (shdrs != NULL &&
			    lseek(fd, (off_t)ehdr.e_shoff, SEEK_SET) == (off_t)ehdr.e_shoff &&
			    read(fd, shdrs, size) == (ssize_t)size) {
				Elf64_Shdr *shstr = &shdrs[ehdr.e_shstrndx];
				char *names = shstr->sh_size > 0 ?
				              malloc((size_t)shstr->sh_size) : NULL;
				if (names != NULL &&
				    lseek(fd, (off_t)shstr->sh_offset, SEEK_SET) == (off_t)shstr->sh_offset &&
				    read(fd, names, shstr->sh_size) == (ssize_t)shstr->sh_size) {
					for (size_t i = 0; i < (size_t)ehdr.e_shnum; i++) {
						if (shdrs[i].sh_name < shstr->sh_size &&
						    strcmp(names + shdrs[i].sh_name, ".text") == 0) {
							addr = (unsigned long)shdrs[i].sh_addr;
							break;
						}
					}
				}
				free(names);
			}
			free(shdrs);
		}
	} else if (ident[EI_CLASS] == ELFCLASS32) {
		Elf32_Ehdr ehdr;
		if (lseek(fd, 0, SEEK_SET) == 0 &&
		    read(fd, &ehdr, sizeof(ehdr)) == (ssize_t)sizeof(ehdr) &&
		    ehdr.e_shoff != 0 && ehdr.e_shnum > 0 &&
		    ehdr.e_shstrndx < ehdr.e_shnum &&
		    (size_t)ehdr.e_shentsize == sizeof(Elf32_Shdr)) {
			size_t size = (size_t)ehdr.e_shnum * sizeof(Elf32_Shdr);
			Elf32_Shdr *shdrs = malloc(size);
			if (shdrs != NULL &&
			    lseek(fd, (off_t)ehdr.e_shoff, SEEK_SET) == (off_t)ehdr.e_shoff &&
			    read(fd, shdrs, size) == (ssize_t)size) {
				Elf32_Shdr *shstr = &shdrs[ehdr.e_shstrndx];
				char *names = shstr->sh_size > 0 ?
				              malloc((size_t)shstr->sh_size) : NULL;
				if (names != NULL &&
				    lseek(fd, (off_t)shstr->sh_offset, SEEK_SET) == (off_t)shstr->sh_offset &&
				    read(fd, names, shstr->sh_size) == (ssize_t)shstr->sh_size) {
					for (size_t i = 0; i < (size_t)ehdr.e_shnum; i++) {
						if (shdrs[i].sh_name < shstr->sh_size &&
						    strcmp(names + shdrs[i].sh_name, ".text") == 0) {
							addr = (unsigned long)shdrs[i].sh_addr;
							break;
						}
					}
				}
				free(names);
			}
			free(shdrs);
		}
	}

	close(fd);
	return addr;
}

int main() {
    printf("Find .text section address: ");
    unsigned long addr;
    scanf("%lx", &addr);
    if (addr != 0 && addr == elf_text_addr_of_self()) print_flag();
    return 0;
}
