import std.stdio;
import std.file;
import std.mmfile;
import std.path;
import std.string;
import std.parallelism;
import std.algorithm;

struct Statistics {
    size_t files;
    size_t blank;
    size_t comment;
    size_t code;
}


int main(string[] args) {
    if (args.length == 0) {
        stderr.writeln("No dirname!");
        return 1;
    }

    getopt
    return 0;
}
