# Lepton-lepton scattering analysis

## Setup

The ntuplizer (from MiniAOD to flat trees) runs in CMSSW_10_6_27 for 2016-2018, CMSSW_13_3_0 for 2022-2023, CMSSW_15_0_2 for 2024, CMSSW_15_0_10 for 2025, and CMSSW_16_0_6_patch1 for 2026. The analyzer runs in CMSSW_15_0_2 for all years. 

```
cmsrel CMSSW_15_0_2
cd CMSSW_15_0_2/src
cmsenv
git clone https://github.com/cecilecaillol/LeptonScattering.git
scram b -j 8
```

In CMSSW_10_6_27, start the singularity (./start_el7.sh) to be able to do cmsenv, and replace the python3 commands by python. 

## Ntuplizer

The relevant codes are in Ntuplizer/plugins:

* SSEMAnlzr: makes flat trees with a SS emu selection, to use in em, eem, and emm SRs/CRs/VRs
* SSMMAnlzr: makes flat trees with a SS mumu selection, to use in mm and mmm SRs/CRs/VRs
* EleEffAnlzr: makes flat trees to measure custome electron ID SFs
* MuEffAnlzr: makes flat trees to measure custome electron ID SFs
* TrgEffAnlzr: makes flat trees to measure custome electron ID SFs
* PUAnlzr: makes 2D histograms to calculate the pileup track multiplicity correction wrt z, relies on pu_lookup_tables.h to apply pileup weights depending on the year
* FidAnlzr: makes flat trees to measure the fiducial cross section after applying the gen-level selection to the signal samples
* ChargeMisidAnlzr: makes flat trees with an ee selection to measure the electron charge misidentification, not used anymore since this background is neglected 
* GenAnlzr: makes flat trees with gen quantities to analyze gen-level distributions of the signal

To run them, go to the test area. You can run locally to test:

```
cmsRun run_ssem_mc2024_cfg.py
```

Then submit to condor (SSEMAnlzr, SSMMAnlzr, or FidAnlzr):
```
voms-proxy-init --voms=cms --valid=48:00
python3 submit_dataset.py --year=2024 --datatype=data --finalstate=ssem # can change finalstate to ssmm to run SSMMAnlzr or fiducial to run FidAnlzr, datatype to mc to run over simulated backgrounds or to signal to run over signal samples, and year to 2016-preVFP, 2016-postVFP, 2017, 2018, 2022-preEE, 2022-postEE, 2023-preBPic, 2023-postBPix, 2024, 2025, or 2026
# run the voms command that was printed to make sure the proxy is sent with the jobs
sh condor_data_2024_ssem/do_submit.sh # change the directory name according to what you want to submit
```
Dataset names, output directories, and analyzers can be edited in submit_dataset.py. When the condor task is completed, you can rerun the same commands to rerun the few jobs that failed, if any. Dont forget to edit worker.sh with the location of the code. 

For EleEffAnlzr, MuEffAnlzr, TrgEffAnlzr, and ChargeMisidAnlzr, the workflow is similar, starting from submit_dataset_eff.py:
```
voms-proxy-init --voms=cms --valid=48:00
python3 submit_dataset_eff.py --year=2024 --datatype=data --efftype=el # can change efftype to mu, trg, chargemisid
# run the voms command that was printed to make sure the proxy is sent with the jobs
sh condor_data_2024_eleff/do_submit.sh # change the directory name according to what you want to submit
```

PUAnlzr is run through crab, eg:
```
crab submit crabConfig_PUMC2024.py
```

When the jobs are completed, hadd the outputs:
```
sh my_hadd_ssem_2024.sh #change to correct year and final state
```


## Analyzer

```
cd LeptonScattering/Analyzer
```

The main codes are stored in bin and can be recompiled with scram b:

* Feasibility_emuSS.cc: makes root files per sample with the directories and histograms needed for the SS emu SR datacards
* Feasibility_mumuSS.cc: makes root files per sample with the directories and histograms needed for the SS mumu SR datacards
* Feasibility_3mu.cc: makes root files per sample with the directories and histograms needed for the 3mu SR datacards
* CR_3lep.cc: makes root files per sample with the directories and histograms needed for the eem, eemm, and emm CR/VR datacards
* CR_3mu.cc: makes root files per sample with the directories and histograms needed for the mmm and mmmm CR/VR datacards
* Electron_ID_efficiency.cc: makes the histograms to compute the custom electron ID SFs
* Muon_ID_efficiency.cc: makes the histograms to compute the custom electron ID SFs
* Trg_efficiency.cc: makes the histograms to compute the trigger SFs
* Generate_PU_LUT.cc: makes the pileup lookup table used in Ntuplizer for PUAnlzr
* FiducialXS.cc: makes a histogram where the second bin is the fiducial cross section after gen-level selection
* GenPlots.cc: makes gen-level histograms for the signal to document in the AN
* FinalSelection_echargemisid.cc: makes the histograms to compute the charge electron misid in data (not used anymore)

Before starting, create the necessary directory structure to store the outputs and plots:
```
sh create_outputdirs.sh
sh create_plotdirs.sh
```
Some of these directories already exist with root files (electron, muon, trg SFs), which can be overwritten if you rerun the corrections. 

To make all the root files needed for the final datacards (can be run in parallel, each one taking more than 1 hour):
```
sh do_feasibility_emuSS_all.sh
sh do_feasibility_mumuSS_all.sh
sh do_feasibility_3mu_all.sh
sh do_cr_3lep_all.sh
sh do_cr_3mu_all.sh
```

Individual years can be run separately too, eg:
```
sh do_feasibility_emuSS_2016-preVFP.sh
```

These codes call some python codes to perform simple histogram operations:

* add_fake_bbb.py: adds shape uncertainties for each bin varied separately, correlated between categories
* Draw_feasibility/cr_XXX: makes prefit data/MC plots
* Create_fake_XXX: makes the nonprompt histograms from the relaxed ntrack selection histograms stored in the root files
* add_thunc.py: makes the histograms for the scale and PDF uncertainties, which requires looping over many histograms (PDF replicas) stored in the original root files
* add_SDunc.py: makes the soft survival shape uncertainty histograms for the signal, by changing the relative fractions of el and sda
* Derive_ZG_correction.py: calculates the ZG correction based on the agreement in the VR (to be run with argument --year = run2 or run3)

To run the PU/el/mu/trg corrections:
```
sh do_pu.sh
sh do_eleff_all.sh
sh do_mueff_all.sh
sh do_trgeff_all.sh
```

## Combine

Install Combine and CombineHarvester in a fresh area:

```
cmsrel CMSSW_14_1_0_pre4
cd CMSSW_14_1_0_pre4/src
cmsenv
git clone https://github.com/cms-analysis/HiggsAnalysis-CombinedLimit.git HiggsAnalysis/CombinedLimit
# IMPORTANT: Checkout the recommended tag on the link above
git clone https://github.com/cms-analysis/CombineHarvester.git CombineHarvester
cd CombineHarvester
git checkout v3.0.0
scram b
```

Copy the codes to make the datacards:
```
cp LeptonScattering/Combine/*.cpp CombineHarvester/CombineTools/bin/.
cp LeptonScattering/Combine/BuildFile.xml CombineHarvester/CombineTools/bin/.
```

Copy the rest of the codes in the Combine area:
```
cd CMSSW_14_1_0_pre4/src
cmsenv
mkdir myLepScat
cd myLepScat
cp LeptonScattering/Combine/* .
```

Run the codes:
```
sh do_all.sh #calls do_run2.sh and do_run3.sh successively, creates datacards, adds autoMCstat, runs maximum likelihood fit and postfit plots
sh do_fiducial_mumu_run2.sh # runs fiducial cross section measurement (can change mumu to emu and run2 to run3)
sh do_gof.sh
sh do_impacts.sh
```

Some useful python files:

* HEPData.py: creates HEPData tar submission file
* DrawFid.py: makes the fiducial cross section plot, numbers are hardcoded there
* Extend_postfit.py: sums run2, run3, and categories for plots combining regions
* Draw_postfit.py: makes postfit plots
* Draw_bkgsub.py: same as above but with the data-bkg ratio panel

