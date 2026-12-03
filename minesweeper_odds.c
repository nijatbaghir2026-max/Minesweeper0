#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[]){
    if(argc != 5){
        fprintf(stderr, "Usage: %s <total_cells> <mines> <clicks> <reshuffle: 0|1>\n", argv[0]);
        return 1;
    }

    char *endptr;
    long total_cells = strtol(argv[1], &endptr, 10);
    if(*endptr != '\0' || total_cells <= 0){
        fprintf(stderr, "Usage: %s <total_cells> <mines> <clicks> <reshuffle: 0|1>\n", argv[0]);
        return 1;
    }

    long mines = strtol(argv[2], &endptr, 10);
    if(*endptr != '\0' || mines < 0 || mines > total_cells){
        fprintf(stderr, "Usage: %s <total_cells> <mines> <clicks> <reshuffle: 0|1>\n", argv[0]);
        return 1;
    }

    long clicks = strtol(argv[3], &endptr, 10);
    if(*endptr != '\0' || clicks <= 0){
        fprintf(stderr, "Usage: %s <total_cells> <mines> <clicks> <reshuffle: 0|1>\n", argv[0]);
        return 1;
    }

    long reshuffle = strtol(argv[4], &endptr, 10);
    if(*endptr != '\0' || (reshuffle != 0 && reshuffle != 1)){
        fprintf(stderr, "Usage: %s <total_cells> <mines> <clicks> <reshuffle: 0|1>\n", argv[0]);
        return 1;
    }


    double survival = 1.0;
    long safe_cells = total_cells - mines;
    if(reshuffle == 0){
        if(clicks > safe_cells){
            survival = 0.0;
        }else{
            for(long i = 0; i < clicks; i++){
            survival *= (double)(safe_cells - i) / (double)(total_cells - i);
            }
        }
    }else{
        if(reshuffle == 1){
            double single_step = (double)safe_cells / (double)total_cells;
            survival = pow(single_step, (double)clicks);
        }
    }

    double risk = 1.0 - survival;
    printf("Survival Probability: %.2f%%\n", survival * 100.0);
    printf("Explosion Probability: %.2f%%\n", risk * 100.0);
    return 0;

}
