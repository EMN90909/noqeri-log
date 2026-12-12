/* SPDX-License-Identifier: Apache-2.0 */
#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
uint64_t nq_log_sink_open(int32_t mode,const char *path){
    FILE *f=NULL;
    if(mode==0)f=stdout;else if(mode==1)f=stderr;
    else if(mode==2&&path&&*path)f=fopen(path,"ab");
    return (uint64_t)(uintptr_t)f;
}
int32_t nq_log_sink_close(uint64_t h){
    if(!h)return -1;FILE *f=(FILE*)(uintptr_t)h;
    if(f==stdout||f==stderr)return fflush(f)==0?0:-2;
    return fclose(f)==0?0:-2;
}
intptr_t nq_log_sink_write(uint64_t h,void *data,size_t n,int32_t flush){
    if(!h||!data||!n||n>12582912||n>INTPTR_MAX)return -1;
    const unsigned char *p=data;
    if(p[n-1]!='\n'||memchr(p,'\n',n-1)||memchr(p,'\r',n-1))return -1;
    FILE *f=(FILE*)(uintptr_t)h;
    #if defined(_WIN32)
    _lock_file(f);
    #else
    flockfile(f);
    #endif
    size_t written=fwrite(data,1,n,f);
    int ok=written==n&&!ferror(f);
    if(flush&&fflush(f)!=0)ok=0;
    #if defined(_WIN32)
    _unlock_file(f);
    #else
    funlockfile(f);
    #endif
    return ok?(intptr_t)n:-2;
}
