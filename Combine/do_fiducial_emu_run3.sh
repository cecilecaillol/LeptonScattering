FiducialLeptonScattering_emu_run3
echo "* autoMCStats 0.0" | tee -a  fidemu_all_5_13p6TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidemu_all_6_13p6TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidemu_all_7_13p6TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidemu_all_8_13p6TeV_.txt
combineCards.py fidemu_all_1_13p6TeV_.txt fidemu_all_2_13p6TeV_.txt fidemu_all_3_13p6TeV_.txt fidemu_all_4_13p6TeV_.txt fidemu_all_5_13p6TeV_.txt fidemu_all_6_13p6TeV_.txt fidemu_all_7_13p6TeV_.txt fidemu_all_8_13p6TeV_.txt > fid_emu_run3.txt
text2workspace.py fid_emu_run3.txt
combine -M FitDiagnostics fid_emu_run3.root --expectSignal=1 --robustFit=1 --cminDefaultMinimizerStrategy 0 --rMin -5 -t -1

combine fid_emu_run3.root -M MultiDimFit -n .bestfitfidemurun3 --saveWorkspace -t -1 --expectSignal=1 --rMin 0.5 --rMax 1.5
combine -M MultiDimFit higgsCombine.bestfitfidemurun3.MultiDimFit.mH120.root --snapshotName MultiDimFit -n .totalfidemurun3 --algo grid --points 100 -t -1 --expectSignal=1 --rMin 0.5 --rMax 1.5
combine -M MultiDimFit higgsCombine.bestfitfidemurun3.MultiDimFit.mH120.root --snapshotName MultiDimFit --fastScan -n .freeze.allfidemurun3 --algo grid --points 100 --freezeParameters allConstrainedNuisances -t -1 --expectSignal=1 --rMin 0.5 --rMax 1.5
plot1DScan.py higgsCombine.totalfidemurun3.MultiDimFit.mH120.root --main-label "Total unc."  --others higgsCombine.freeze.allfidemurun3.MultiDimFit.mH120.root:"Stat only":4 --output breakdown_fidemurun3_exp --breakdown "syst,stat"


