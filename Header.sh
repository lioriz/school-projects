#!/bin/bash
# Usage example:
#       ./Header.sh -f hello -o -m MakeFileTemplate -d

moduleMode=flase
makefileMode=flase
overrideMode=flase

usage="Insert:\n-f module name\n-d create directory\n-m copy make file from path/file\n-o to override existing file\n"

########## Get Arguments ########## 

shift $((OPTIND-1))
while getopts ":df:om:" o; do
    case "${o}" in
        d)
            moduleMode=true
            ;;
        o)
            overrideMode=true
            ;;
        f)
            module="${OPTARG^}"
            ;;
        m)
            makefileMode=true
            makefilePath="${OPTARG}"
            ;;
        \?)
            printf "$usage"
            exit 1
            ;;
    esac
done

########## Header FILE ########## 

if [ -z "${module}" ]
then
    echo "ERROR: filename is mandatory"
    printf "$usage"
    exit 1
fi

fileName=$module.h
header=${module^^}

if [ "$moduleMode" = true ] 
then
    
    mkdir -p $module
    headerPath="$module"

else
    headerPath="."
fi

if [ -f $headerPath/$fileName ] && [ "$overrideMode" = flase ]; then
    echo "Header file exists, use -o to override file."
    exit 1
fi

echo "#ifndef __${header}_H__" > $headerPath/$fileName
echo "#define __${header}_H__" >> $headerPath/$fileName
echo "#endif // __${header}_H__" >> $headerPath/$fileName

########## CPP FILE ########## 
if [ "$moduleMode" = true ]
then

    cppFileName=$module.cpp

    if [ -f "$headerPath/$cppFileName" ] && [ "$overrideMode" = flase ]; then
        echo "Cpp file exists, use -o to override file."
        exit 1
    fi

    echo "#include \"$fileName\"" > $headerPath/$module.cpp

fi

########## Make FILE ########## 
if [ "$makefileMode" = true ] && [ "$moduleMode" = true ]
then

    makefileFirstLine="NAME = $module"

    if [ -f $headerPath/Makefile ] && [ "$overrideMode" = flase ]; then
        echo "Cpp file exists, use -o to override file."
        exit 1
    fi

    cp "$makefilePath" "$headerPath/Makefile"
    sed -i "1s/.*/$makefileFirstLine/" $headerPath/Makefile
fi 

#$uppercase={lowwer^^} may not work on any bash version
#For bash versions older than 4.0:

#module="$1"
#module="$(tr '[:lower:]' '[:upper:]' <<< ${module:0:1})${module:1}"
#header=$(echo "$module" | tr '[:lower:]' '[:upper:]')
