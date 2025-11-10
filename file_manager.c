#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void copy_file(const char *src, const char *dest);
int find_string_in_file(const char *filename, const char *search_str);
void show_help(char *program_name);
int main(int argc, char *argv[]) {
	if (argc < 2 || argc > 4) {
		show_help(argv[0]);
		return 1;
	}
	if (strcmp(argv[1], "-h") == 0) {
		show_help(argv[0]);
		return 0;
	}

	if (strcmp(argv[1], "-d") == 0) {
		if (argc != 3) {
			fprintf(stderr, "Error: Delete option requires exactly one filename\n");
			fprintf(stderr, "Usage: %s -d <filename>\n", argv[0]);
			return 1;
		}
		if (remove(argv[2]) == 0) {
			printf("File '%s' deleted successfully.\n", argv[2]);
		} else {
			perror("Delete failed");
			return 1;
		}
		return 0;
	}

	if (strcmp(argv[1], "-s") == 0) {
		if (argc != 4) {
			fprintf(stderr, "Error: Search option requires filename and search string\n");
			fprintf(stderr, "Usage: %s -s <filename> \"<search_string>\"\n", argv[0]);
			return 1;
		}
		int result = find_string_in_file(argv[2], argv[3]);
		if (result == -1) {
			perror("Error opening file for search");
			return 1;
		} else if (result) {
			printf("\nSearch completed. String found in file.\n");
		} else {
			printf("\nSearch completed. String not found in file.\n");
		}
		return 0;
	}

	if (argc != 4) {
		fprintf(stderr, "Error: Copy and move options require source and destination\n");
		fprintf(stderr, "Usage: %s [-c | -m] <source> <destination>\n", argv[0]);
		return 1;
	}

	if (strcmp(argv[1], "-c") == 0) {
		copy_file(argv[2], argv[3]);
		printf("File copied successfully.\n");
	}  else if (strcmp(argv[1], "-m") == 0) {
		copy_file(argv[2], argv[3]);
		if (remove(argv[2]) == 0) {
			printf("File moved successfully.\n");
		} else {
			perror("Move failed - could not remove original file");
			return 1;
		}
	} else {
		fprintf(stderr, "Error: Invalid option.\n");
		show_help(argv[0]);
		return 1;
	}
	return 0;
}

void copy_file(const char *src, const char *dest) {
	FILE *fp_src = fopen(src, "rb");
	FILE *fp_dest = fopen(dest, "wb");
	if (!fp_src || !fp_dest) {
		perror("Error opening file");
		exit(EXIT_FAILURE);
	}

	char buffer[1024];
	size_t bytes;

	while ((bytes = fread(buffer, 1, sizeof(buffer), fp_src)) > 0) {
			if (fwrite(buffer, 1, bytes, fp_dest) != bytes) {
				perror("Error writing to destination file");
				fclose(fp_src);
				fclose(fp_dest);
				exit(EXIT_FAILURE);
			}
	}

	fclose(fp_src);
	fclose(fp_dest);
}

int find_string_in_file(const char *filename, const char *search_str) {
	FILE *fp = fopen(filename, "r");
	if (!fp) return -1;

	char line[256];
	int line_number = 1; 
	int found = 0;

	while (fgets(line, sizeof(line), fp)) {
		if (strstr(line, search_str) != NULL) {
			printf("Line %d: %s", line_number, line);
			found = 1;
		}
		line_number++;
	}

	fclose(fp);
	return found; 
}

void show_help(char *program_name) {
	printf("File Manager - A simple file management tool\n\n");
	printf("Usage: %s [OPTION] <source> <destination>\n\n", program_name);
	printf("Options:\n");
	printf("  -c    Copy source file to destination\n");
	printf("  -m    Move (rename) source file to destination\n");
	printf("  -d    Delete source file\n");
	printf("  -s    Search for string in file\n");
	printf("  -h    Show this help message\n\n");
	printf("Examples:\n");
	printf("  %s -c file1.txt file2.txt\n", program_name);
	printf("  %s -s document.txt \"search text\"\n", program_name);
}
