#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#include "../core/prayertimes.h"

typedef struct {
    char *place;
    int  time_format;
    bool mini;
    bool xfce;
    bool ntrm;
} ui_opts;

const char *TIMES_NAMES[] = {
    "Fajr",
    "Fajr iqama",
    "Sunrise",
    "Duhr",
    "Duhr iqama",
    "Asr",
    "Asr iqama",
    "Sunset",
    "Magrib",
    "Magrib iqama",
    "Isha",
    "Isha iqama"
};

void help() {
    printf("usage: prayer [OPTION...] [ARG...]\n");
    printf("  --tz     <TIMEZONE>    timezone\n");
    printf("  --lat    <LATITUDE>    latitude\n");
    printf("  --lng    <LONGITUDE>   longitude\n");
    printf("  --method <METHOD>      fajr and isha calculation method\n");
    printf("  --asr    <ASR>         asr juristic calculation method\n");
    printf("  --highlat <HIGHLAT>    high latitude adjustment method\n");
    printf("  --mini                 only show the remaining time\n");
    printf("  --xfce                 xfce panel genmon compatible output\n");
    printf("  --ntrm                 show the times in an ntrm window\n");
    printf("  --help                 show this help\n");
    printf("\n");

    printf("METHOD:\n");
    printf("  makkah\n");
    printf("  egypt\n");
    printf("  qatar\n");
    printf("  karachi\n");
    printf("  isna\n");
    printf("  mwl\n");
    printf("  algeria\n");
    printf("  jordan\n");
    printf("  kuwait\n");
    printf("  england_birmingham\n");
    printf("  england_london\n");
    printf("  germany_munchen\n");
    printf("  germany_aachen\n");
    printf("\n");

    printf("ASR:\n");
    printf("  shafii\n");
    printf("  hanafi\n");
    printf("\n");

    printf("HIGHLAT:\n");
    printf("  none\n");
    printf("  midnight\n");
    printf("  one_seventh\n");
    printf("  angle_based\n");
}

byte str2method(char *str) {
    if      (strcmp(str, "custom")             == 0) { return CUSTOM; }
    else if (strcmp(str, "makkah")             == 0) { return MAKKAH; }
    else if (strcmp(str, "egypt")              == 0) { return EGYPT; }
    else if (strcmp(str, "qatar")              == 0) { return QATAR; }
    else if (strcmp(str, "karachi")            == 0) { return KARACHI; }
    else if (strcmp(str, "isna")               == 0) { return ISNA; }
    else if (strcmp(str, "mwl")                == 0) { return MWL; }
    else if (strcmp(str, "algeria")            == 0) { return ALGERIA; }
    else if (strcmp(str, "jordan")             == 0) { return JORDAN; }
    else if (strcmp(str, "kuwait")             == 0) { return KUWAIT; }
    else if (strcmp(str, "england_birmingham") == 0) { return ENGLAND_BIRMINGHAM; }
    else if (strcmp(str, "england_london")     == 0) { return ENGLAND_LONDON; }
    else if (strcmp(str, "germany_munchen")    == 0) { return GERMANY_MUNCHEN; }
    else if (strcmp(str, "germany_aachen")     == 0) { return GERMANY_AACHEN; }
    else {
        printf("ERROR: unknown method '%s'\n", str);
        help();
        exit(1);
    }
}

byte str2asr(char *str) {
    if      (strcmp(str, "shafii") == 0) { return SHAFII; }
    else if (strcmp(str, "hanafi") == 0) { return HANAFI; }
    else {
        printf("ERROR: unknown asr method '%s'\n", str);
        help();
        exit(1);
    }
}

byte str2highlat(char *str) {
    if      (strcmp(str, "none")        == 0) { return NONE; }
    else if (strcmp(str, "midnight")    == 0) { return MIDNIGHT; }
    else if (strcmp(str, "one_seventh") == 0) { return ONE_SEVENTH; }
    else if (strcmp(str, "angle_based") == 0) { return ANGLE_BASED; }
    else {
        printf("ERROR: unknown high latitude method '%s'\n", str);
        help();
        exit(1);
    }
}

void print_time(short t, int format) {
    short h = t / 60,
        m = t % 60,
        p = 0;
    if (format == TIME_12) {
        if (h > 12) p = 1, h -= 12;
        if (h == 0) h = 12;
    }
    printf("%02d:%02d", h, m);
    if (format == TIME_12)
        printf(p ? " PM" : " AM");
}

void handle_env(prayer_time *pt, ui_opts *opts) {
    char *val;

    if ((val = getenv("PRAYER_PLACE")) != NULL) {
        opts->place = val;
    }
    if ((val = getenv("PRAYER_TZ")) != NULL) {
        pt->opts.time_zone = atof(val);
    }
    if ((val = getenv("PRAYER_LAT")) != NULL) {
        pt->opts.lat = atof(val);
    }
    if ((val = getenv("PRAYER_LNG")) != NULL) {
        pt->opts.lng = atof(val);
    }
    if ((val = getenv("PRAYER_METHOD")) != NULL) {
        pt->opts.calc_method = METHODS[str2method(val)];
    }
    if ((val = getenv("PRAYER_ASR")) != NULL) {
        pt->opts.asr_juristic = str2asr(val);
    }
    if ((val = getenv("PRAYER_HIGHLAT")) != NULL) {
        pt->opts.adjust_high_lats = str2highlat(val);
    }
}

void parse_args(int argc, char **argv, prayer_time *pt, ui_opts *opts) {
    for (int i = 1; i < argc; ++i) {
        if (strcmp("--help", argv[i]) == 0) {
            help();
            exit(0);

        } else if (strcmp("--mini", argv[i]) == 0) {
            opts->mini = true;

        } else if (strcmp("--xfce", argv[i]) == 0) {
            opts->xfce = true;

        } else if (strcmp("--ntrm", argv[i]) == 0) {
            opts->ntrm = true;

        } else if (strcmp("--tz", argv[i]) == 0) {
            pt->opts.time_zone = atof(argv[++i]);

        } else if (strcmp("--lat", argv[i]) == 0) {
            pt->opts.lat = atof(argv[++i]);

        } else if (strcmp("--lng", argv[i]) == 0) {
            pt->opts.lng = atof(argv[++i]);

        } else if (strcmp("--method", argv[i]) == 0) {
            pt->opts.calc_method = METHODS[str2method(argv[++i])];

        } else if (strcmp("--asr", argv[i]) == 0) {
            pt->opts.asr_juristic = str2asr(argv[++i]);

        } else if (strcmp("--highlat", argv[i]) == 0) {
            pt->opts.adjust_high_lats = str2highlat(argv[++i]);
        }
    }
}

void print_rem() {
}

// each row has its remaining time as a second line: it takes no room, except
// under the cursor
#define NTRM_CSS \
    "window.ntrm .ntview { padding: 4px 0; }" \
    "window.ntrm gridview.itemview > child {" \
    " margin: 1px 8px; padding: 0; border-radius: 6px; }" \
    "window.ntrm gridview.itemview > child:hover:not(:selected) { background: none; }" \
    "window.ntrm gridview.itemview > child box.itemrow {" \
    " margin: 0; padding: 2px 0; border-spacing: 0; }" \
    "window.ntrm gridview.itemview > child:selected box.itemrow { padding: 1px 0; }" \
    "window.ntrm gridview.itemview .sub { font-size: 1px; opacity: 0; }" \
    "window.ntrm gridview.itemview > child:selected .sub { font-size: medium; opacity: 1; }"

pid_t spawn_ntrm() {
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // child: becomes ntrm, reading the protocol on its stdin
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);

        // ntrm reports events on stdout; nothing here needs them
        if (freopen("/dev/null", "w", stdout) == NULL) perror("/dev/null");

        execlp("ntrm", "ntrm", "script",
               "--window", "--center", "--size=300x230",
               "--class=prayer", "--title=prayer", "--search=off",
               "-sb", "#ffc107", "-sf", "black",
               "--css", NTRM_CSS,
               (char *) NULL);
        // only reached if execlp fails
        perror("execlp ntrm");
        _exit(127);
    }

    // parent: redirect our own stdout to the pipe's write end so all the
    // existing printf(...) calls below flow straight into ntrm's stdin
    close(pipefd[0]);
    dup2(pipefd[1], STDOUT_FILENO);
    close(pipefd[1]);

    return pid;
}

// one item per prayer; an item with a known id is replaced where it is, so
// sending them again leaves the cursor alone
static void send_items(prayer_time *pt, int format, short time_now) {
    FOR_PRAYER(p, TIMES, {
            printf(":: item \"%s\t\t", TIMES_NAMES[p]);
            print_time(pt->times[p], format);
            printf("\" id=%d sub=\"", (int) p);
            short rem = remaining_to(pt->times, time_now, p);
            if (rem == 0) {
                printf("time for %s", TIMES_NAMES[p]);
            } else {
                bool neg = rem < 0;
                if (neg) rem *= -1;
                print_time(rem, TIME_24);
                if (IS_IQAMA(p)) {
                    printf(" (iqama)");
                }
                printf(neg ? " passed" : " remaining");
            }
            printf("\"\n");
        });
    fflush(stdout);
}

// refresh the window when the minute changes, until it is closed.
// The clock is polled each second, which also catches up after a suspend or a
// clock change, unlike one long sleep
static void keep_updated(prayer_time *pt, int format, pid_t ntrm_pid,
                         struct tm shown) {
    while (waitpid(ntrm_pid, NULL, WNOHANG) == 0) {
        sleep(1);

        time_t t_t = time(NULL);
        struct tm now = *localtime(&t_t);
        bool new_day = now.tm_yday != shown.tm_yday ||
            now.tm_year != shown.tm_year;
        if (!new_day && now.tm_hour == shown.tm_hour &&
            now.tm_min == shown.tm_min) continue;

        if (new_day) {
            calculate_for(pt, 1900 + now.tm_year, 1 + now.tm_mon, now.tm_mday);
        }
        send_items(pt, format, now.tm_hour * 60 + now.tm_min);
        shown = now;
    }
}

int main(int argc, char **argv) {
    time_t t_t = time(NULL);
    struct tm *t = localtime(&t_t);
    struct tm started = *t;
    prayer_time pt;
    ui_opts opts;
    byte nxt;
    byte real_nxt;
    short rem;

    pt_init(&pt);
    pt.opts.calc_method      = METHODS[QATAR];
    pt.opts.asr_juristic     = SHAFII;
    pt.opts.adjust_high_lats = ANGLE_BASED;
    pt.opts.lat              = 25.2899589;
    pt.opts.lng              = 51.4974742;
    pt.opts.time_zone        = 3;

    opts.place       = NULL;
    opts.time_format = TIME_12;
    opts.mini        = false;
    opts.xfce        = false;
    opts.ntrm        = false;

    int year = 1900 + t->tm_year;
    int month = 1+ t->tm_mon;
    int day = t->tm_mday;
    short time_now = t->tm_hour * 60 + t->tm_min;

    handle_env(&pt, &opts);
    parse_args(argc, argv, &pt, &opts);

    calculate_for(&pt, year, month, day);

    real_nxt = next_time(pt.times, time_now);
    nxt = closest_index(real_nxt);

    // print_time(time_now, opts.time_format);
    // printf(" %04d.%02d.%02d\n\n", year, month, day);

    if (opts.mini) {
        rem = remaining_to(pt.times, time_now, real_nxt);
        if (rem == 0) {
            printf("%s", TIMES_NAMES[real_nxt]);
        } else if (IS_IQAMA(real_nxt)) {
            print_time(rem, TIME_24);
            printf("i");
        } else {
            print_time(rem, TIME_24);
        }
        printf("\n");

    } else if (opts.xfce) {
        printf("<txt>");
        rem = remaining_to(pt.times, time_now, real_nxt);
        if (rem == 0) {
            printf("%s", TIMES_NAMES[real_nxt]);
        } else if (IS_IQAMA(real_nxt)) {
            print_time(rem, TIME_24);
            printf("i");
        } else {
            print_time(rem, TIME_24);
        }
        printf("</txt>\n<tool>\n");
        if (opts.place) printf("*%s*\n", opts.place);
        FOR_PRAYER(p, TIMES, {
                printf("%s\t\t", TIMES_NAMES[p]);
                print_time(pt.times[p], opts.time_format);
                printf("\n");
                if (p == nxt) {
                    rem = remaining_to(pt.times, time_now, real_nxt);
                    printf("    ");
                    if (rem == 0) {
                        printf("time for %s", TIMES_NAMES[real_nxt]);
                    } else if (IS_IQAMA(real_nxt)) {
                        print_time(rem, TIME_24);
                        printf(" to iqama");
                    } else {
                        print_time(rem, TIME_24);
                        printf(" remaining");
                    }
                    printf("\n");
                }
            });
        printf("</tool>\n");

    } else if (opts.ntrm) {
        pid_t ntrm_pid = spawn_ntrm();
        // the window may close while we write to it
        signal(SIGPIPE, SIG_IGN);

        // one column of centred rows
        printf(":: set layout=grid grid-columns=1 label-width=40\n");
        send_items(&pt, opts.time_format, time_now);

        int selected = 0, i = 0;
        FOR_PRAYER(p, TIMES, {
                if (p == real_nxt) selected = i;
                ++i;
            });
        // after the items, so that the row exists
        printf(":: set cursor=%d\n", selected);
        fflush(stdout);

        keep_updated(&pt, opts.time_format, ntrm_pid, started);

    } else {
        if (opts.place) printf("*%s*\n", opts.place);
        FOR_PRAYER(p, TIMES, {
                printf("%s\t\t", TIMES_NAMES[p]);
                print_time(pt.times[p], opts.time_format);
                printf("\n");
                if (p == nxt) {
                    rem = remaining_to(pt.times, time_now, real_nxt);
                    printf("    ");
                    if (rem == 0) {
                        printf("time for %s", TIMES_NAMES[real_nxt]);
                    } else if (IS_IQAMA(real_nxt)) {
                        print_time(rem, TIME_24);
                        printf(" to iqama");
                    } else {
                        print_time(rem, TIME_24);
                        printf(" remaining");
                    }
                    printf("\n");
                }
            });
    }

    return 0;
}
