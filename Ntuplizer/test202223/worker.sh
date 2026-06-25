#!/bin/bash
set -e

echo "=== Job started on $(hostname)"
echo "Args: $@"

CFGFILE=$1
INPUTFILE=$2
FINAL_OUTDIR=$3
CONDOR_DIR=$4
JSONFILE=$5   # may be empty

BASENAME=$(basename ${INPUTFILE})

echo "Input  : $INPUTFILE"
echo "Output : $FINAL_OUTDIR/$BASENAME"
echo "TMPDIR : $TMPDIR"

export X509_USER_PROXY=${CONDOR_DIR}/myproxy509

# Setup CMSSW
source /cvmfs/cms.cern.ch/cmsset_default.sh
export SCRAM_ARCH=el9_amd64_gcc12
cd /afs/cern.ch/work/c/ccaillol/LeptonScatteringMINIv4Patchv2/CMSSW_13_3_0/src/LeptonScattering/Ntuplizer/test
eval `scram runtime -sh`

# Create local output directory
LOCAL_OUTDIR=${TMPDIR}/cmssw_output
mkdir -p ${LOCAL_OUTDIR}

# Run CMSSW
cmsRun ${CFGFILE} \
    inputFile=${INPUTFILE} \
    outputDir=${LOCAL_OUTDIR} \
    jsonFile=${JSONFILE}

# Copy output
#mkdir -p ${OUTDIR}
#cp job_output/ntuple.root ${OUTDIR}/${BASENAME}
xrdcp -f ${LOCAL_OUTDIR}/ntuple.root root://eosuser.cern.ch/${FINAL_OUTDIR}/${BASENAME}

echo "=== Job finished"

