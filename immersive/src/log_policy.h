#ifndef UMAVR_LOG_POLICY_H
#define UMAVR_LOG_POLICY_H
// Only named files produced by this mod. Leave pre-upgrade backups, captures,
// documents, consent and language preferences alone. Never enumerate children.
static BOOL uma_log_name(const WCHAR *name) {
    static const WCHAR *const fixed[] = {
        L"bootstrap-probe.log",
        L"discovery-survey-001.log",
        L"home-boundary-obs-001.log",
        L"home-method-code-obs-001.log",
        L"home-method-flow-obs-001.log",
        L"home-render-contract-001.log",
        L"home-selective-obs-001.log",
        L"immersive-001.emergency.log",
        L"immersive-001.emergency.previous.log",
        L"immersive-001.health.log",
        L"immersive-001.health.previous.log",
        L"immersive-001.log",
        L"immersive-001.previous.log",
        L"immersive-source-survey-001.log",
        L"openxr-probe-001.log",
        L"source-probe-001.log",
        L"stereo-008-home-owner-survey-001.log",
        L"stereo-008-home-owner-survey-002.log",
        L"update.log"
    };
    for(unsigned i=0;i<sizeof(fixed)/sizeof(fixed[0]);++i)
        if(!_wcsicmp(name,fixed[i]))return TRUE;
    static const WCHAR *const prefixes[]={L"training-selection-",L"outfit-",L"training-body-"};
    for(unsigned i=0;i<sizeof(prefixes)/sizeof(prefixes[0]);++i) {
        const WCHAR *s=name;
        size_t n=wcslen(prefixes[i]); if(_wcsnicmp(s,prefixes[i],n))continue;
        s+=n;
        size_t a=wcsspn(s,L"0123456789");if(!a||a>10||s[a]!=L'-')return FALSE;
        s+=a+1;
        size_t b=wcsspn(s,L"0123456789");
        return b&&b<=20&&!_wcsicmp(s+b,L".jsonl");
    }
    return FALSE;
}
static BOOL uma_log_folder(WCHAR *folder) {
    DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",folder,MAX_PATH);
    if(n<3 || n>=MAX_PATH-96 || folder[1]!=L':' || folder[2]!=L'\\')return FALSE;
    for(DWORD i=3;i<=n;++i){
        if(i<n&&folder[i]!=L'\\')continue;
        WCHAR save=folder[i];folder[i]=0;
        DWORD a=GetFileAttributesW(folder);folder[i]=save;
        if(a==INVALID_FILE_ATTRIBUTES || (a & FILE_ATTRIBUTE_REPARSE_POINT))return FALSE;
    }
    wcscat(folder,L"\\UmaVR");
    if(!CreateDirectoryW(folder,NULL)&&GetLastError()!=ERROR_ALREADY_EXISTS)return FALSE;
    DWORD a=GetFileAttributesW(folder);
    return a!=INVALID_FILE_ATTRIBUTES && (a&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))==FILE_ATTRIBUTE_DIRECTORY;
}
static BOOL uma_log_text(const WCHAR *path,const char *value) {
    HANDLE file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
    if(file==INVALID_HANDLE_VALUE)return FALSE;
    char raw[16];DWORD n=0;
    BOOL ok=ReadFile(file,raw,sizeof(raw),&n,NULL)&&n==strlen(value)&&!memcmp(raw,value,n);
    CloseHandle(file);return ok;
}
static BOOL uma_log_write(const WCHAR *path,const char *value){
    WCHAR tmp[MAX_PATH];
    int n=swprintf(tmp,MAX_PATH,L"%ls.%lu.tmp",path,(unsigned long)GetCurrentProcessId());
    if(n<0||n>=MAX_PATH)return FALSE;
    HANDLE h=CreateFileW(tmp,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE)return FALSE;
    DWORD written=0;
    BOOL ok=WriteFile(h,value,(DWORD)strlen(value),&written,NULL)&&written==strlen(value)&&FlushFileBuffers(h);
    CloseHandle(h);
    if(ok&&MoveFileExW(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return TRUE;
    DeleteFileW(tmp);return FALSE;
}
static BOOL uma_log_start(void) {
    WCHAR base[MAX_PATH],marker[MAX_PATH],pref[MAX_PATH],path[MAX_PATH];
    if(!uma_log_folder(base))return FALSE;
    swprintf(marker,MAX_PATH,L"%ls\\logging-policy-v2.txt",base);
    swprintf(pref,MAX_PATH,L"%ls\\logging-enabled.txt",base);
    if(uma_log_text(marker,"complete"))return uma_log_text(pref,"on");
    if(GetFileAttributesW(marker)!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return FALSE;
    DWORD attr=GetFileAttributesW(pref);
    if(attr!=INVALID_FILE_ATTRIBUTES&&(attr&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)))return FALSE;
    if(!uma_log_write(pref,"off"))return FALSE;
    swprintf(path,MAX_PATH,L"%ls\\*",base);
    WIN32_FIND_DATAW entry;
    HANDLE find=FindFirstFileW(path,&entry); if(find==INVALID_HANDLE_VALUE)return FALSE;
    BOOL ok=TRUE;
    do {
        if((entry.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||!uma_log_name(entry.cFileName))continue;
        if(wcslen(base)+wcslen(entry.cFileName)+2>MAX_PATH){ok=FALSE;continue;}
        swprintf(path,MAX_PATH,L"%ls\\%ls",base,entry.cFileName);
        if((GetFileAttributesW(base)&FILE_ATTRIBUTE_REPARSE_POINT)||
           (GetFileAttributesW(path)&FILE_ATTRIBUTE_REPARSE_POINT)||!DeleteFileW(path))ok=FALSE;
    }while(FindNextFileW(find,&entry));
    if(GetLastError()!=ERROR_NO_MORE_FILES)ok=FALSE;
    FindClose(find);
    if(ok)uma_log_write(marker,"complete");
    return FALSE;
}
#endif
