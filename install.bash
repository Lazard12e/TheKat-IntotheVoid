#!/usr/bin/env bash

RED='\033[0;31m'
GREEN='\033[0;32m'
BLUE='\033[0;34m'
CIAN='\033[0;36m'
BROWN='\033[0;33m'
YELLOW='\033[1;33m'
WHITE='\033[1;37m'
NULLC='\033[0m'
BLACK='\033[0;30m'

LOADTEXT="Cooking..."

show_loading() {
    local pid=$1
    local delay=0.1
    local spinstr='▁▂▄▆▀▆▄▂'

    while kill -0 "$pid" 2>/dev/null; do
        if [ -s "build/compiler.log" ]; then
            while IFS= read -r line; do
                echo -e "$line"
            done < build/compiler.log
            > build/compiler.log
        fi

        local temp=${spinstr#?}
        printf "\r %s ~> $LOADTEXT " "${spinstr:0:1}"
        spinstr=$temp${spinstr%"$temp"}
        sleep $delay
    done
    printf "\r\033[K"
}


GXXVERSION=$(g++ -dumpfullversion)

show_header() {
    clear
    echo ""
    echo -e "${CIAN}⊃⊰⊰──∼∼∼──⊱⊱⊂ ${WHITE}The Katros 0.45-a nt ${CIAN}⊃⊰⊰──∼∼∼──⊱⊱⊂${NULLC}"
    echo -e "g++ version: ${WHITE}$GXXVERSION${NULLC}"
    echo ""
}


CPU=" 
  ${YELLOW}░░  ░░  ░░  ░░       
  ${WHITE}▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒${YELLOW}░░   
░░${WHITE}▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▒     
  ▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▒${YELLOW}░░${GREEN}███
${YELLOW}░░${WHITE}▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓${GREEN}████  
  ${WHITE}▒▓▓▓▓▓▓▓▓▓▓▓▓${GREEN}████${YELLOW}░   
░░${WHITE}▒▓▓▓▓▓▓▓▓▓▓▓${GREEN}███${WHITE}▒     
  ${WHITE}▒▓▓${GREEN}███${WHITE}▓▓▓▓${GREEN}████${WHITE}▓▒${YELLOW}░░   
░░${WHITE}▒▓▓▓${GREEN}████${WHITE}▓${GREEN}████${WHITE}▓▓▒     
  ${WHITE}▒▓▓▓▓${GREEN}███████${WHITE}▓▓▓▒${YELLOW}░░   
░░${WHITE}▒▓▓▓▓▓▓${GREEN}████${WHITE}▓▓▓▓▒     
  ${WHITE}▒▒▒▒▒▒▒▒${GREEN}███${WHITE}▒▒▒▒▒${YELLOW}░░   
    ░░  ░░ ${GREEN}█${YELLOW}░░  ░░ ${NULLC}    
"



clear

echo ""
echo -e "${CIAN}⊃⊰⊰──∼∼∼──⊱⊱⊂ ${WHITE}The Katros 0.45-a nt ${CIAN}⊃⊰⊰──∼∼∼──⊱⊱⊂${NULLC}"

echo -e "              ┌──┐    ┌──┐              "
echo -e "                                        "
echo -e "              ${YELLOW}▒${WHITE}██      ██${YELLOW}▒${NULLC}              "
echo -e "         ${YELLOW}▒  ▒▒${WHITE}█████   ████${YELLOW}▒▒  ▒${NULLC}         "
echo -e "        ${YELLOW}▒▒ ▒▒${WHITE}██████  ██████${YELLOW}▒▒ ▒▒${NULLC}        "
echo -e "      ${YELLOW}▒▒▒  ${BROWN}░░${NULLC}▓▓${YELLOW}▒▒${BROWN}░░░░░░${YELLOW}▒▒${NULLC}▓▓${BROWN}░░  ${YELLOW}▒▒▒${NULLC}      "
echo -e "      ${YELLOW}▒▒▒▒▒▒▒▒▒${NULLC}${BLUE}███${BROWN}░░░░${BLUE}███${YELLOW}▒▒▒▒▒▒▒▒▒${NULLC}      "
echo -e "     ${YELLOW}▒▒▒▒▒▒▒▒${NULLC}${BLUE}████0█${BROWN}░░${BLUE}█0████${YELLOW}▒▒▒▒▒▒▒▒${BROWN}     "
echo -e "     ${BROWN}░░${YELLOW}▒▒▒▒${NULLC}${BLUE}███▞▞█0█${BROWN}░░${BLUE}█0█▞▞███${YELLOW}▒▒▒▒${BROWN}░░     "
echo -e "     ${BROWN}░░░░░${BLUE}███████0█${BROWN}░░${BLUE}█0███████${BROWN}░░░░░     "
echo -e "      ${BROWN}░░░░${BLUE}█████${WHITE}▓▓▓▓▓▓▓▓▓▓${BLUE}█████${BROWN}░░░░      "
echo -e "        ${BROWN}░░${BLUE}████${WHITE}▓▓▓▓▓▓▓▓▓▓▓▓${BLUE}████${BROWN}░░        "
echo -e "     ${YELLOW}▒${BROWN}░   ░${BLUE}█${WHITE}▓▓▓▓▓▓▓${BLACK}██${WHITE}▓▓▓▓▓▓▓${NULLC}${BLUE}█${BROWN}░   ░${YELLOW}▒${NULLC}     "
echo -e "     ${YELLOW}▒▒${BROWN}░░░░░${WHITE}▓▓▓${BLACK}██████████${WHITE}▓▓▓${BROWN}░░░░░${YELLOW}▒▒${NULLC}     "
echo -e "       ${YELLOW}▒▒▒▒▒▒▒${WHITE}▓▓▓▓▓▓▓▓▓▓▓▓${YELLOW}▒▒▒▒▒▒▒${NULLC}       "
echo -e "          ${YELLOW}▒▒▒▒▒${WHITE}▓▓▓▓▓▓▓▓▓▓${YELLOW}▒▒▒▒▒${NULLC}          "
echo -e "                                        "

echo ""
echo -e "g++ version: ${WHITE}$GXXVERSION${YELLOW}... ${CIAN}I ${GREEN}have ${RED}5 ${BLUE}pills${NULLC}..."
echo ""

DEVICE=""
ARCHITECTURE=""

while true; do
    echo "1) Linux"
    echo "2) Windows"
    echo "3) Android"
    echo "4) WebAssembly"
    echo ""
    echo -e " ${WHITE}--- Experimentaltal ---${NULLC}"
    echo ""
    echo "5) PSVita"
    echo ""
    echo "Choose wisely... or simply select your device :|"

    echo ""
    read -p "Come on... choose: " option

    case "$option" in
        1)
            show_header

            echo -e "     ${BLACK}▒▒▒▒▒▒${NULLC}     "
            echo -e "    ${BLACK}▒${WHITE}██${BLACK}▒▒${WHITE}██${BLACK}▒    "
            echo -e "    ${BLACK}▒${WHITE}█${BLACK}▓▒▒▓${WHITE}█${BLACK}▒    "
            echo -e "    ${BLACK}▒${WHITE}█${YELLOW}████${WHITE}█${BLACK}▒${NULLC}    "
            echo -e "   ${BLACK}▒▒▒▒${YELLOW}██${BLACK}▒▒▒▒${NULLC}   "
            echo -e " ${BLACK}░▒▒${WHITE}▓▓▓▓▓▓▓▓${BLACK}▒▒░${NULLC} "
            echo -e "${BLACK}░▒${WHITE}▓▓▓▓▓▓▓▓▓▓▓▓${BLACK}▒░${NULLC}"
            echo -e "${BLACK}░${YELLOW}██${WHITE}▓${YELLOW}██${WHITE}▓▓▓▓${YELLOW}██${WHITE}▓${YELLOW}██${BLACK}░${NULLC}"
            echo -e "${YELLOW}███████${WHITE}▓▓${YELLOW}███████${NULLC}"
            echo -e " ${YELLOW}██████${WHITE}▓▓${YELLOW}██████${NULLC} "
            echo -e "  ${YELLOW}█████${BLACK}▒▒${YELLOW}█████${NULLC}"
            echo ""

            echo "Linux? Wow, good choice."
            DEVICE="linux"
            break
            ;;
        2)
            show_header
            echo -e "${CIAN} 
 █████ ██████████ 
██████ ███████████
▀▀▀▀▀▀ ███████████
██████ ███████████
██████ ▀▀▀▀▀▀▀▀▀▀▀
██████ ███████████
 █████ ██████████ 
            ${NULLC}
            "
            echo "Windows?... Open the windows! A little more work."
            DEVICE="windows"
            break
            ;;
        3) 
        show_header
        echo -e " ${GREEN}
 ╲                    ╱ 
  ╲                  ╱  
   ╲ ▐████████████▋ ╱   
   ▐████████████████▋   
  ██▋ ▜██████████  ▜██  
▐███  ▐██████████▋ ▐███▋
████████████████████████
▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃▃
${NULLC}
        "
            echo "Android! Wow, you'll need to put in more work."
            DEVICE="android"
            break
            ;;
        4)
            show_header

            echo -e " ${BLUE}
    █████████   █████████
    █████████   █▓▓▓▓▓▓▓█
    ███████████████████▓█
    ███████████████████▓█
    █████████████████████
    █████████████████████
    █░███░█░███░██░░░████
    ██░███░███░██░███░███
    ███░█░█░█░███░░░░░███
    ███░█░█░█░██░█████░██
    ████░███░███░█████░██
    █████████████████████
        ${NULLC}
"

            echo "WebAssembly? Hmmm, not so bad, you can play on iPhone, Macintosh... Windows Phone?!"
            if ! command -v em++ >/dev/null 2>&1; then
                echo "You don't have the Emscripten sdk (emsdk)"
                exit 1
            else
                echo "Ok! You have the Emscripten sdk!"
                DEVICE="webassembly"
                ARCHITECTURE="meh"
                em++ --version
            fi
            break
            ;;
        *)
            show_header
            echo ""
            echo "Come on! Select one."
            echo ""
            ;;
        5)
            show_header

            echo -e " ${BLUE}
            ██████▙
            ██▘ ▜██▋
            ██   ▐█▋
            ██  ▐██
            ██ ▐██▛
            ██
     ██████ ██ ███
    ██▙     ██   ▜███
     ███▙   ██     ▜██
        ███ ██ ██████
        ${NULLC}
"

            echo "Oh, PSVita?! hmm..."
            if ! command -v vdpm >/dev/null 2>&1; then
                echo "You don't have the PSVita package manager (vdpm)"
                exit 1
            else
                echo "Ok! You have the PSVita Packager Manager!"
                DEVICE="psvita"
                ARCHITECTURE="meh"
                vdpm --version
            fi
            break
            ;;
        *)
            show_header
            echo ""
            echo "Come on! Select one."
            echo ""
            ;;
    esac
done

if [ ! "$DEVICE" = "psvita" ] && [ ! "$DEVICE" = "webassembly" ]; then
    echo "Alright! $DEVICE was selected, let's get to work! ...Wait, what architecture are you going to use?"
fi

while true; do
    if [ "$DEVICE" = "psvita" ]; then
        break
    fi

    if [ "$DEVICE" = "webassembly" ]; then
        break
    fi

    if [ "$DEVICE" = "linux" ]; then
        echo "1) x86_64"
        echo "2) x86"
        echo "(Soon) ARM64 (armv8)"

        read -p "Okay! I'll be waiting: " archlinux

        case "$archlinux" in
            1) 
                show_header
                echo -e "$CPU"
                echo ""
                echo "The classic! x86_64!"
                ARCHITECTURE="x86_64"
                break
                ;;
            2) 
                show_header
                echo -e "$CPU"
                echo ""
                echo "Wow, a toaster? Well, x86."
                ARCHITECTURE="x86"
                break
                ;;
            ##3) 
                #clear
                #echo -e "$CPU"
                #echo ""
                #echo "Hmm, Raspberry? PinePhone?... I don't know."
                #ARCHITECTURE="ARMv8"
                #break
                #;;
            *)
                show_header
                echo -e "$CPU"
                echo ""
                echo "Huh? Did you fall asleep?"
                echo ""
                ;;
        esac
    elif [ "$DEVICE" = "windows" ]; then
        echo "1) x86_64"
        echo "2) x86"

        read -p "Okay! I'll be waiting: " archwindows

        case "$archwindows" in
            1)  
                show_header
                echo -e "$CPU"
                echo ""
                echo "The classic! x86_64!"
                ARCHITECTURE="x86_64"
                break
                ;;
            2)
                show_header
                echo -e "$CPU"
                echo ""
                echo "Wow, a toaster? Well, x86."
                ARCHITECTURE="x86"
                break
                ;;
            x) 
                if command -v cmatrix >/dev/null 2>&1; then
                    cmatrix 
                    show_header
                    echo -e "$CPU"
                    echo ""
                    echo "hehehe, Easter Egg!!"
                else
                    show_header
                fi
                echo ""
                ;;
            *)
                show_header
                echo -e "$CPU"
                echo ""
                echo "Huh? Did you fall asleep?"
                echo ""
                ;;
        esac
    elif [ "$DEVICE" = "android" ]; then
        #echo "1) Release"
        echo "1) Debug"

        read -p "Okay! I'll be waiting: " archandroid

        case "$archandroid" in
            #1)
                #show_header
                #echo -e "$CPU"
                #echo ""
                #echo "Surfing the seas of the releases!"
                #ARCHITECTURE="RELEASE"
                #break
                #;;
            1)
                show_header
                echo -e "$CPU"
                echo ""
                echo "Hmm, are you a supervisor or something like that?"
                ARCHITECTURE="DEBUG"
                break
                ;;
            *)
                show_header
                echo -e "$CPU"
                echo "ZZZ... UH! sorry"
                ;;
        esac
    fi
done


confirm=$(echo "$confirm" | tr '[:upper:]' '[:lower:]')

confirmclear=$(echo "$confirm" | tr '[:upper:]' '[:lower:]')

if [ "$DEVICE" != "android" ]; then
    echo "Are you sure? Here is the data: arch $ARCHITECTURE, device $DEVICE"
    read -p "[Y/n] " confirm

else

    #if ! command -v gradle >/dev/null 2>&1; then
        #echo "... Hey! ${RED}You don't have Gradle!${NULLC} Install it using your package manager or via SDKMAN!"
        #exit 1
    #fi

    if ! command -v adb >/dev/null 2>&1; then
        echo -e "${YELLOW}[WARNING]: Oh, I see you don't have ADB on your system; I recommend installing it!.${NULLC}"
    fi

    ADBDEVICE=$(adb devices | grep -v "List of devices attached" | grep -v "^$" | wc -l)
    echo "Are you sure? Here is the data: launch $ARCHITECTURE for $DEVICE"
    echo "Hold on a second! Do you want your project to be squeaky clean?"
    

    read -p "[y/N] " confirmclear

    while true; do
        case "$confirmclear" in
            y)

                rm -rf app/.cxx 
                gradle clean &

                LOADTEXT="Cleaning... "
                show_loading $!

                wait $!
                RESULT=$?
                break
                ;;
            n|"")  
                
                break
                ;;
            *)  
                break
                ;;
        esac
    done

    show_header
    echo -e "$CPU"
    echo ""

    echo "Alright, time to compile?"
    
    read -p "[Y/n] " confirm
fi



confirm=$(echo "$confirm" | tr '[:upper:]' '[:lower:]')
APKPATH=""

case "$confirm" in
    y|"")
        show_header
        mkdir -p builder
        echo ""
        echo "Let's go! Get your tomato sauce ready; I'm going to compile now... just a sec..."
        echo ""

        if [ "$DEVICE" = "linux" ]; then
            if [ "$ARCHITECTURE" = "x86_64" ] ; then 
                mkdir -p builder/linux/x86_64
                g++ $(find src -type f \( -name "*.cpp" -o -name "*.c" \)) -O2 -o builder/linux/x86_64/TheKatITV -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer &
                show_loading $!
                wait $!
                RESULT=$?
                if [ $RESULT -eq 0 ]; then
                    cp -r src/assets builder/linux/x86_64/
                fi
            elif [ "$ARCHITECTURE" = "x86" ]; then 
                mkdir -p builder/linux/x86
                g++ $(find src -type f \( -name "*.cpp" -o -name "*.c" \)) -O2 -o builder/linux/x86/TheKatITV -m32 -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer &
                show_loading $!
                wait $!
                RESULT=$?
                if [ $RESULT -eq 0 ]; then
                    cp -r src/assets builder/linux/x86/
                fi
            fi
        elif [ "$DEVICE" = "windows" ]; then
            if [ "$ARCHITECTURE" = "x86_64" ] ; then 
                mkdir -p builder/windows/x86_64
                x86_64-w64-mingw32-windres src/resource.rc builder/windows/x86_64/resource.o  
                x86_64-w64-mingw32-g++ $(find src -type f \( -name "*.cpp" -o -name "*.c" \)) -O2 -o builder/windows/x86_64/TheKatITV.exe -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -static-libgcc -static-libstdc++ &
                LOADTEXT="Cooking... "
                show_loading $!
                wait $!
                RESULT=$?
                if [ $RESULT -eq 0 ]; then
                    cp src/lib/Windows/*.dll builder/windows/x86_64/
                    cp -r src/assets builder/windows/x86_64/
                fi
            elif [ "$ARCHITECTURE" = "x86" ]; then 
                mkdir -p builder/windows/x86
                i686-w64-mingw32-windres src/resource.rc builder/windows/x86_64/resource.o  
                i686-w64-mingw32-g++ $(find src -type f \( -name "*.cpp" -o -name "*.c" \)) -O2 -o builder/windows/x86/TheKatITV.exe -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -static-libgcc -static-libstdc++ &
                show_loading $!
                wait $!
                RESULT=$?
                if [ $RESULT -eq 0 ]; then
                    cp src/lib/Windows/*.dll builder/windows/x86/
                    cp -r src/assets builder/windows/x86/
                fi
            fi
        fi 
        if [ "$ARCHITECTURE" = "RELEASE" ]; then


            CC= CXX= gradle clean assembleRelease -Pandroid.externalNativeBuild.cmake.arguments="-DSDL2MIXER_VENDORED=ON -DSDL2IMAGE_VENDORED=ON -DSDL2TTF_VENDORED=ON" &
            LOADTEXT="Cooking... "
            show_loading $!
            
            wait $!
            RESULT=$?

            if [ $RESULT -eq 0 ]; then
                APKPATH="app/build/outputs/apk/release/app-release-unsigned.apk"
            fi
        elif [ "$ARCHITECTURE" = "DEBUG" ]; then

            CC= CXX= gradle clean assembleDebug -Pandroid.externalNativeBuild.cmake.arguments="-DSDL2MIXER_VENDORED=ON -DSDL2IMAGE_VENDORED=ON -DSDL2TTF_VENDORED=ON" &
            LOADTEXT="Cooking... "

            show_loading $!

            wait $!
            RESULT=$?

            if [ $RESULT -eq 0 ]; then
                APKPATH="app/build/outputs/apk/debug/app-debug.apk"
            fi
        elif [ "$DEVICE" = "psvita" ]; then

            mkdir -p builder/psvita/

            {
                arm-vita-eabi-g++ -Wno-psabi $(find src -type f \( -name "*.cpp" -o -name "*.c" \)) -O2 -std=c++17 -Wl,-q \
                -I$VITASDK/arm-vita-eabi/include \
                -I$VITASDK/arm-vita-eabi/include/SDL2 \
                -L$VITASDK/arm-vita-eabi/lib \
                -o builder/psvita/TheKatITV.elf \
                -lSDL2_mixer -lSDL2_image -lSDL2_ttf -lSDL2 \
                -lmodplug -lopusfile -lopus -lxmp -lvorbisfile -lvorbis -logg \
                -lwebpdemux -lwebp -ljpeg -lfreetype -lpng -lbz2 -lz -lm -lpthread \
                -lSceDisplay_stub -lSceCtrl_stub -lSceAudio_stub -lSceAudioIn_stub \
                -lSceSysmodule_stub -lSceGxm_stub -lSceCommonDialog_stub \
                -lSceAppUtil_stub -lSceTouch_stub -lSceHid_stub -lSceMotion_stub && \
                vita-elf-create builder/psvita/TheKatITV.elf builder/psvita/TheKatITV.velf && \
                vita-make-fself -s builder/psvita/TheKatITV.velf builder/psvita/eboot.bin && \
                vita-mksfoex -s TITLE_ID=DBK4T1TV "The Kat - Into the Void!" builder/psvita/param.sfo && \
                vita-pack-vpk -s builder/psvita/param.sfo -b builder/psvita/eboot.bin \
                --add src/assets=assets \
                builder/psvita/TheKatITV.vpk
            } &

            PID=$!
            LOADTEXT="Cooking... "
            show_loading $PID

            wait $PID
            RESULT=$?

            if [ ! $RESULT -eq 0 ]; then
                echo "Oh :( The Compilation was Failed!"
            fi
        elif [ "$DEVICE" = "webassembly" ]; then

            mkdir -p builder/web/
            cp src/assets/Images/Other/ico2.ico builder/web/
            emcc -c src/include/SDL2/SDL_FontCache.c -s USE_SDL=2 -s USE_SDL_TTF=2 -o /tmp/test.o &

            {
                em++ $(find src -type f -name "*.cpp") builder/web/obj/*.o -O2 -o builder/web/index.html \
                    -s USE_SDL=2 \
                    -s USE_SDL_IMAGE=2 \
                    -s SDL2_IMAGE_FORMATS='["png"]' \
                    -s USE_SDL_TTF=2 \
                    -s USE_SDL_MIXER=2 \
                    -s SDL2_MIXER_FORMATS='["ogg"]' \
                    -s ALLOW_MEMORY_GROWTH=1 \
                    --shell-file="shell.html" \
                    --preload-file src/assets@assets
            } &

            PID=$!
            LOADTEXT="Cooking... "
            show_loading $PID

            wait $PID
            RESULT=$?

            if [ ! $RESULT -eq 0 ]; then
                echo "Oh :( The Compilation was Failed!"
            fi
        fi


        if [ $RESULT -eq 0 ]; then
            show_header
            echo -e "$CPU"
            echo ""

            if [ "$DEVICE" = "psvita" ]; then
                echo -e "${GREEN}Boom! Now throw in some onion and get cooking!${NULLC}"
            else
                echo -e "${GREEN}Boom! Now throw in some onion and get cooking!${NULLC} Do you want to open it and try it out right now?"
            fi

            if [ "$DEVICE" = "linux" ]; then
                echo "
                       HOLD ON!!! It's recommended to convert your build into an 
                    AppImage to make distribution easier or if you just want it for 
                    local use, then no worries. But if you do want to distribute that 
                        binary, you'd better get it ready... or wait, I can 
                            convert it to an AppImage for you want me to?
                        (I might not have actually done it yet, though, hehehe.)
                "
            elif [ "$DEVICE" = "windows" ]; then
                echo "
                    HOLD ON A SEC!!! It's recommended to convert your build into a 
                    ZIP file to make distribution easier—though if you're keeping 
                    it local, then no worries. But if you *do* want to distribute 
                    that .exe, you might want to package it up... or wait, I can 
                                convert it to a ZIP for you—want me to? 
                           (I might not have actually done it yet, heh heh).
                "
            elif [ "$DEVICE" = "android" ]; then
                echo "
                    Your APK was saved in app/build/outputs/apk!
                "
            elif [ "$DEVICE" = "psvita" ]; then
                echo "
                    Your vpk was saved in builder/psvita!
                "
            elif [ "$DEVICE" = "webassembly" ]; then
                echo "
                    Your vpk was saved in builder/web!
                "
            fi

            echo ""
        else
            echo ""
            echo -e "Huh? Well, a little problem... um... I don't know, ${RED}sorry :(${NULLC}"
            echo ""
            exit 1
        fi
        ;;
    n)
        clear
        echo -e "Oh, okay :( See you soon."
        exit 1
        ;;
    *)
        clear
        echo -e "${RED}Huh? PANIC!! AHHH!"
        exit 1
        ;;
esac

if [ "$DEVICE" != "psvita" ] && [ "$DEVICE" != "webassembly" ]; then
    if [ "$DEVICE" != "android" ]; then
        read -p "Open? [y/N]: " open
    else
        read -p "Install? (Device Detected: $ADBDEVICE) [y/N]: " open

    fi
else
    exit 0
fi

case "$open" in
    n|"")
        exit 1
        ;;
    y)
        echo -e "${GREEN}Opening!...${NULLC}"
        if [ "$DEVICE" = "linux" ]; then
            ./builder/$DEVICE/$ARCHITECTURE/TheKatITV
        elif [ "$DEVICE" = "windows" ]; then
            wine ./builder/$DEVICE/$ARCHITECTURE/TheKatITV.exe
        elif [ "$DEVICE" = "android" ]; then
            if [ $ADBDEVICE -eq 1 ]; then
                adb install $APKPATH
            else 
                echo "... There's no one around here!"
                exit 1
            fi
        fi
        exit 0
        ;;  
    *)
        exit 1
        ;;
esac
