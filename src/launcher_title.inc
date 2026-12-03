static const unsigned char expected[1][32]={{
    0x67,0x8c,0x9e,0x1f,0x67,0xa9,0xb3,0x4c,0xd9,0x90,0x49,0xe2,0x99,0x75,0x1e,0x8d,
    0xc3,0x89,0x0b,0x1c,0xe8,0xfd,0x0e,0x09,0x17,0x9b,0x7e,0x1d,0x3c,0x71,0xfc,0x05}};
static struct {char nand[32768],key[32768],key_cache[32768],cache[32768];} dlc;
static int verify_system_backup(void* context,const char* path,const char* image,
                                RecompLauncherCBiosVerify* out) {
    (void)context;(void)image;memset(out,0,sizeof *out);
    size_t size=0;void* cached=SDL_LoadFile(dlc.key,&size);
    out->ok=cached && size==16;SDL_free(cached);
    if(out->ok){snprintf(out->detail,sizeof out->detail,"Wii system data is ready.");return 1;}
    if(!path || !*path){snprintf(out->detail,sizeof out->detail,"Select your Wii system backup.");return 1;}
    char error[256]={0};
    if(wii_system_backup_check(path,error,sizeof error)) {
        out->needs_regen=1;snprintf(out->detail,sizeof out->detail,"Ready to import your Wii system data.");
    } else snprintf(out->detail,sizeof out->detail,"%s",error);
    return 1;
}
static int prepare_system_backup(const char* path,char* error,size_t capacity,
                                RecompLauncherCPrepareProgressFn progress,void* context) {
    if(progress)progress(context,0,"Importing Wii system data...");
    if(!wii_system_backup_import(path,dlc.key_cache,error,capacity))return 0;
    snprintf(dlc.key,sizeof dlc.key,"%s",dlc.key_cache);
    if(progress)progress(context,1,"Wii system data is ready.");
    return 1;
}
static char dlc_path[32768],dlc_status[128];
static const char* const dlc_patterns[]={"*.wad"};
static int import_dlc(void* context,const char* path,char* error,size_t capacity) {
    (void)context;WiiWadInstallResult result={0};
    if(!wii_wad_install(path,dlc.key,dlc.nand,0x0001000577523945ull,&result,error,capacity))return 0;
    wii_launcher_mods_dlc_installed();
    if(!recomp_atomic_file_store(dlc.cache,path,strlen(path))) {
        fprintf(stderr,"DLC installed, but its source path could not be saved\n");
    }
    snprintf(dlc_status,sizeof dlc_status,"Installed");return 1;
}
static bool prepare_dlc(RecompLauncherCGameInfo* game,const char* nand,const char* directory) {
    const char* key=getenv("WIILLR_COMMON_KEY");const char* base=SDL_GetBasePath();
    if(!base || strlen(nand)>=sizeof dlc.nand ||
       snprintf(dlc.cache,sizeof dlc.cache,"%s/dlc.cfg",directory)>=(int)sizeof dlc.cache)return false;
    strcpy(dlc.nand,nand);
    if(snprintf(dlc.key_cache,sizeof dlc.key_cache,"%s/wii-common-key.bin",directory)>=(int)sizeof dlc.key_cache)return false;
    const int length=key && *key?snprintf(dlc.key,sizeof dlc.key,"%s",key):
        snprintf(dlc.key,sizeof dlc.key,"%s",dlc.key_cache);
    if(length<0 || length>=(int)sizeof dlc.key)return false;
    dlc_path[0]=0;size_t size=0;void* saved=SDL_LoadFile(dlc.cache,&size);
    if(saved && size<sizeof dlc_path && !memchr(saved,0,size)){memcpy(dlc_path,saved,size);dlc_path[size]=0;}
    SDL_free(saved);snprintf(dlc_status,sizeof dlc_status,"Optional");
    WiiFs* fs=wii_fs_mount(nand,0,0);
    if(fs) {
        unsigned count=0;
        if(!wii_es_ticket_views(fs,0x0001000577523945ull,NULL,0,&count) && count) {
            unsigned valid=0;for(unsigned n=1;n<=5;n++)if(wii_es_verify_content(fs,0x0001000577523945ull,n))valid++;
            if(valid)snprintf(dlc_status,sizeof dlc_status,"Installed (%u packs)",valid);
        }
        wii_fs_unmount(fs);
    }
    game->import_dlc=import_dlc;game->dlc_path=dlc_path;game->dlc_status=dlc_status;
    game->dlc_patterns=dlc_patterns;game->num_dlc_patterns=1;game->dlc_filter_desc="Wii downloadable content (*.wad)";
    static const char* const system_patterns[]={"*.bin"};
    game->has_bios=1;game->bios_name="Wii system backup";
    game->bios_patterns=system_patterns;game->num_bios_patterns=1;
    game->bios_filter_desc="Original BootMii Wii backup (*.bin)";
    game->bios_verify_for_rom=verify_system_backup;
    game->bios_prepare_with_progress=prepare_system_backup;
    game->bios_prepare_title="Import Wii system data";
    game->bios_prepare_note="Choose your original BootMii nand.bin. The game reads the needed system data automatically.";
    game->bios_prepare_button="Import system backup";
    game->bios_prepare_busy_status="Importing Wii system data...";
    game->bios_prepare_success_status="Wii system data is ready.";
    return true;
}
static bool view_supported(void) {
#if WIILLR_MM9_RENDERER
    return wii_mm9_renderer_view_supported();
#else
    return false;
#endif
}
bool wii_launcher_verify(const void* image,size_t size) {
    unsigned char actual[32];
    recompui_sha256_compute(image,size,actual);
    return !memcmp(actual,expected[0],sizeof actual);
}

static bool verify_file(const char* path) {
    FILE* file=fopen(path,"rb");
    if(!file)return false;
    bool ok=false;
    if(!fseek(file,0,SEEK_END)) {
        long size=ftell(file);
        if(size>=0x100 && size<=0x5800000 && !fseek(file,0,SEEK_SET)) {
            void* image=malloc((size_t)size);
            if(image) {
                ok=fread(image,1,(size_t)size,file)==(size_t)size &&
                    wii_launcher_verify(image,(size_t)size);
                free(image);
            }
        }
    }
    fclose(file);return ok;
}

static bool installed_valid(const char* image,const char* nand,unsigned uid,unsigned gid) {
    WiiFs* fs=wii_fs_mount(nand,uid,(uint16_t)gid);
    uint64_t title=0;uint32_t count=0;unsigned char view[0xd8];
    WiiTitleLaunch launch={0};int32_t result=0;
    /* Derive the accepted boot hash from the installed ticket/TMD contract,
     * never from an arbitrary file chosen in the launcher. */
    bool valid=fs && wii_fs_boot_title(fs,&title) &&
        wii_es_ticket_views(fs,title,view,1,&count)==0 && count==1 &&
        wii_es_prepare_launch(fs,title,view,&launch,&result);
    if(valid) {
        /* This first launcher consumer is Mega Man 9 (USA), IOS37. */
        valid=title==0x0001000157523945ull && launch.ios==0x100000025ull &&
            wii_launcher_verify(launch.image,launch.size);
    }
    wii_es_release_launch(&launch);
    if(fs)wii_fs_unmount(fs);
    return valid && verify_file(image);
}
static int import_base(const char* path,char* out,size_t capacity,char* error,size_t error_capacity) {
    WiiWadBaseInstallResult result={0};
    static const WiiWadBaseIdentity original={0x0001000157523945ull,0x0000000100000025ull,
        {0x58,0x85,0x8c,0x85,0x66,0xa5,0x5e,0xde,0xec,0xc6,
         0xef,0x91,0x82,0xd7,0x6b,0x61,0xc3,0x89,0x71,0x42}};
    if(!wii_wad_install_base(path,dlc.key,dlc.nand,&original,&result,error,error_capacity))return 0;
    const int count=snprintf(out,capacity,"%s/%s",dlc.nand,result.boot_path);
    if(count<0 || (size_t)count>=capacity ||
       !installed_valid(out,dlc.nand,result.installed.uid,result.group_id)) {
        snprintf(error,error_capacity,"The installed Mega Man 9 game could not be verified.");return 0;
    }
    if(!recomp_atomic_file_store(rom_cache_path,out,strlen(out)))
        fprintf(stderr,"Game installed, but its source path could not be saved\n");
    return 1;
}

int wii_launcher_start(const char* image,const char* nand,unsigned uid,unsigned gid,
    bool force,bool check_only,char* selected,size_t capacity) {
    const bool valid=installed_valid(image,nand,uid,gid);
    if(check_only && !valid) {
        fprintf(stderr,"launcher: import the supported Mega Man 9 (USA) WAD first\n");return 2;
    }
    if(strlen(image)>=capacity)return 2;
    strcpy(selected,image);
    if(check_only) {
        puts("{\"launcher_title_verified\":true,\"window_opened\":false}");
        return 0;
    }
    const char* directory=getenv("WIILLR_USER_DIR");
    char* pref=NULL;
    if(!directory || !*directory) {
        pref=SDL_GetPrefPath("RetroPortingToolKit","Mega Man 9");directory=pref;
    }
    if(!directory || snprintf(config_path,sizeof config_path,"%s/config.ini",directory)>=(int)sizeof config_path ||
       snprintf(rom_cache_path,sizeof rom_cache_path,"%s/boot.cfg",directory)>=(int)sizeof rom_cache_path) {
        SDL_free(pref);return 2;
    }
    RecompLauncherCGameInfo game={0};
    launcher_profile_apply("wii",&game);
    game.name="Mega Man 9";game.region="USA";
    game.known_sha256=(const uint8_t(*)[32])expected;game.num_known_sha256=1;
    game.num_players=1;game.config_path=config_path;game.rom_cache_path=rom_cache_path;
    static const char* const wad_patterns[]={"*.wad"};
    game.rom_patterns=wad_patterns;game.num_rom_patterns=1;game.rom_filter_desc="Mega Man 9 (USA) game WAD (*.wad)";
    game.setup_wizard_supported=1;game.needs_setup=!valid;
    game.prepare_disc=import_base;game.prepare_use_selected_rom=1;
    game.prepare_required_before_continue=1;game.host_persists_paths=1;
    game.prepare_section_title="Import game";game.prepare_disc_label="Import game WAD";
    game.prepare_disc_note="Select your Mega Man 9 (USA) game WAD and import it. Add the DLC WAD from the main menu afterward.";
    game.prepare_busy_status="Importing Mega Man 9...";game.prepare_success_status="Mega Man 9 is ready.";
    if(!prepare_dlc(&game,nand,directory)){SDL_free(pref);return 2;}
    if(!wii_launcher_mods_prepare(&game,directory,nand)){SDL_free(pref);return 2;}
    if(!wii_launcher_peripherals_prepare(&game,directory)){SDL_free(pref);return 2;}
    game.settings_bindings=1;
    static const char* const actions[]={"Previous weapon (L)","Next weapon (R)"};
    game.assist_binding_labels=actions;game.assist_binding_count=2;
    if(view_supported()) {
        game.has_supersampling=1;
        game.internal_resolution_labels=resolution_labels;
        game.internal_resolution_values=resolution_values;
        game.num_internal_resolutions=6;
        game.internal_resolution_note="Raster resolution for geometry and effects. Bitmap artwork retains its original detail.";
        game.aspect_labels=view_labels;game.num_aspect_labels=4;
        game.aspect_setting_label="View";
        game.aspect_setting_help="Fit to screen adapts the gameplay view to the window. Original 4:3 keeps the original view.";
    }
    load_settings(&game);
    int action=RECOMP_LAUNCHER_RESULT_LAUNCH;
    /* Keep the launcher's selected SDL instance valid for the game. */
    recomp_launcher_set_preserve_sdl(1);
    if(!valid || force || !settings.skip_launcher || !launch_devices_ready(&game))
        action=recomp_launcher_run_window("Mega Man 9",&settings,&game,NULL,
            valid?image:NULL,selected,capacity);
    SDL_free(pref);
    if(action==RECOMP_LAUNCHER_RESULT_QUIT)return 1;
    if(action!=RECOMP_LAUNCHER_RESULT_LAUNCH || !installed_valid(selected,nand,uid,gid)) {
        fprintf(stderr,"launcher: launch unavailable or selected content is unsupported\n");
        return 2;
    }
    if(strlen(selected)>=sizeof boot_image)return 2;
    strcpy(boot_image,selected);game_info=game;
    wii_launcher_mods_start();
    char volume[8];snprintf(volume,sizeof volume,"%d",settings.enable_audio?settings.volume:0);
    if(!set_env("WIILLR_WINDOW","1") || !set_env("GCN_WINDOW","1") ||
       !set_env("WIILLR_WINDOW_TITLE","Mega Man 9") ||
       !set_env("GCN_AUDIO_VOLUME",volume))return 2;
    /* Keep the host session available for live unmute; the user's audio
     * switch controls host gain. Guest audio and explicit QA overrides stay. */
    if(!getenv("GCN_AUDIO") && !set_env("GCN_AUDIO","1"))return 2;
    wii_launcher_input_reset();active=true;return 0;
}

