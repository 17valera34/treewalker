#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

static int total_dirs = 0;
static int total_files = 0;

// ANSI цвета для терминала
#define COLOR_DIR   "\033[1;34m"  // синий
#define COLOR_FILE  "\033[0;32m"  // зелёный
#define COLOR_RESET "\033[0m"
#define COLOR_ERR   "\033[1;31m"  // красный

void format_size(long long size, char *out, size_t len)
{
    const char *units[] = {"B", "KB", "MB", "GB"};
    int idx = 0;
    double s = (double)size;

    while(s > 1024 && idx < 3)
    {
        s /= 1024;
        idx++;
    }

    snprintf(out, len, "%.2f %s", s, units[idx]);
}

int scan_dir(const char *path, int indent_level)
{
    DIR *d = opendir(path);
    if(!d)
    {
        fprintf(stderr, COLOR_ERR "Error: cannot open directory %s\n" COLOR_RESET, path);
        return 1;
    }

    struct dirent *den;
    struct stat st;
    char full_path[1024];

    while((den = readdir(d)) != NULL)
    {
        if(strcmp(den->d_name, ".") == 0 || strcmp(den->d_name, "..") == 0)
        {
            continue;
        }

        for(int i = 0; i < indent_level; i++)
        {
            printf("  ");
        }

        snprintf(full_path, sizeof(full_path), "%s/%s", path, den->d_name);

        if(stat(full_path, &st) != 0)
        {
            fprintf(stderr, COLOR_ERR "Error: cannot stat %s\n" COLOR_RESET, den->d_name);
            continue;
        }

        if(S_ISDIR(st.st_mode))
        {
            printf("|-%s" COLOR_DIR " [DIR]" COLOR_RESET "\n", den->d_name);
            scan_dir(full_path, indent_level + 1);
            total_dirs++;
        }
        else if(S_ISREG(st.st_mode))
        {
            char size_buf[32];
            format_size((long long)st.st_size, size_buf, sizeof(size_buf));
            printf("|-%s" COLOR_FILE " [FILE]" COLOR_RESET " (%s)\n", den->d_name, size_buf);
            total_files++;
        }
    }
    
    closedir(d);
    return 0;
}

int main(int argc, char *argv[])
{
    if(argc != 2)
    {
        printf("error\n");
        return 1;
    }

    if(scan_dir(argv[1], 0) != 0)
    {
        return 1;
    }

    printf("Summary:\n");
    printf("  Directories: %d\n", total_dirs);
    printf("  Files:       %d\n", total_files);

    return 0;
}