hadd -f ../auxiliaries/shapes/leptonscattering_run3.root /afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Analyzer/datacards/datacard_*run3.root
LeptonScattering_run3
#echo "* autoMCStats 0.0" | tee -a  leptonscattering_all_5_13p6TeV_.txt
#echo "* autoMCStats 0.0" | tee -a  leptonscattering_all_6_13p6TeV_.txt
#echo "* autoMCStats 0.0" | tee -a  leptonscattering_all_7_13p6TeV_.txt
#echo "* autoMCStats 0.0" | tee -a  leptonscattering_all_12_13p6TeV_.txt
#echo "* autoMCStats 0.0" | tee -a  leptonscattering_all_13_13p6TeV_.txt
echo "* autoMCStats 0.0" | tee -a  leptonscattering_all_*_13p6TeV_.txt
combineCards.py emuSS_nt0=leptonscattering_all_1_13p6TeV_.txt emuSS_nt2=leptonscattering_all_2_13p6TeV_.txt emuSS_nt1OS=leptonscattering_all_3_13p6TeV_.txt emuSS_nt1SS=leptonscattering_all_4_13p6TeV_.txt WZCR_eem=leptonscattering_all_5_13p6TeV_.txt WZCR_emm=leptonscattering_all_6_13p6TeV_.txt WZCR_mmm=leptonscattering_all_13_13p6TeV_.txt ZGCR_emm=leptonscattering_all_7_13p6TeV_.txt > emuSS_run3.txt
combineCards.py mumuSS_nt0=leptonscattering_all_8_13p6TeV_.txt mumuSS_nt2=leptonscattering_all_9_13p6TeV_.txt mumuSS_nt1OS=leptonscattering_all_10_13p6TeV_.txt mumuSS_nt1SS=leptonscattering_all_11_13p6TeV_.txt WZCR_eem=leptonscattering_all_5_13p6TeV_.txt WZCR_emm=leptonscattering_all_6_13p6TeV_.txt WZCR_mmm=leptonscattering_all_13_13p6TeV_.txt ZGCR_emm=leptonscattering_all_7_13p6TeV_.txt > mumuSS_run3.txt
combineCards.py mmm=leptonscattering_all_12_13p6TeV_.txt WZCR_eem=leptonscattering_all_5_13p6TeV_.txt WZCR_emm=leptonscattering_all_6_13p6TeV_.txt WZCR_mmm=leptonscattering_all_13_13p6TeV_.txt ZGCR_emm=leptonscattering_all_7_13p6TeV_.txt > mmm_run3.txt
combineCards.py emuSS_nt0=leptonscattering_all_1_13p6TeV_.txt emuSS_nt2=leptonscattering_all_2_13p6TeV_.txt emuSS_nt1OS=leptonscattering_all_3_13p6TeV_.txt emuSS_nt1SS=leptonscattering_all_4_13p6TeV_.txt mumuSS_nt0=leptonscattering_all_8_13p6TeV_.txt mumuSS_nt2=leptonscattering_all_9_13p6TeV_.txt mumuSS_nt1OS=leptonscattering_all_10_13p6TeV_.txt mumuSS_nt1SS=leptonscattering_all_11_13p6TeV_.txt mmm=leptonscattering_all_12_13p6TeV_.txt WZCR_eem=leptonscattering_all_5_13p6TeV_.txt WZCR_emm=leptonscattering_all_6_13p6TeV_.txt WZCR_mmm=leptonscattering_all_13_13p6TeV_.txt ZGCR_emm=leptonscattering_all_7_13p6TeV_.txt > final_run3.txt
combineCards.py mumuSS_nt0=leptonscattering_all_8_13p6TeV_.txt mumuSS_nt2=leptonscattering_all_9_13p6TeV_.txt mumuSS_nt1OS=leptonscattering_all_10_13p6TeV_.txt mumuSS_nt1SS=leptonscattering_all_11_13p6TeV_.txt mmm=leptonscattering_all_12_13p6TeV_.txt WZCR_eem=leptonscattering_all_5_13p6TeV_.txt WZCR_emm=leptonscattering_all_6_13p6TeV_.txt WZCR_mmm=leptonscattering_all_13_13p6TeV_.txt ZGCR_emm=leptonscattering_all_7_13p6TeV_.txt > mmscat_run3.txt
#text2workspace.py final_run3.txt 
#combine -M FitDiagnostics final_run3.root --expectSignal=1 --robustFit=1 --cminDefaultMinimizerStrategy 0 --rMin -5 -t -1
#cp fitDiagnosticsTest.root fitDiagnosticsTest_run3.root
#PostFitShapesFromWorkspace --output postfit.root -f fitDiagnosticsTest_run3.root:fit_b --postfit=true --sampling -d final_run3.txt -w final_run3.root 
