/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
static int CreateFileA(const char *path,int access,int shared,void *sa,int create,int attr,void *tmp) {
    assert(shared==(access==GENERIC_READ) && !sa && attr==1 && !tmp);
    assert((create==CREATE_NEW)==(access==GENERIC_WRITE));
    assert(!strchr(path,'/') && !strchr(path,'\\'));
    return open(path,access==GENERIC_READ ? O_RDONLY : (O_WRONLY|O_CREAT|O_EXCL),0600);
}
static int MoveFileA(const char *a,const char *b) {
    assert(!strchr(a,'/') && !strchr(b,'/'));
    return rename(a,b)==0;
}
