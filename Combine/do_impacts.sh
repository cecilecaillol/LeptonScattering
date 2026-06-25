combineTool.py -M Impacts -d final_cmb.root --rMin -1.0 --doInitialFit --allPars --expectSignal=1.0 -n t1 -m 120 -t -1
combineTool.py -M Impacts -d final_cmb.root -o impacts.json --rMin -1.0 --doFits -n t1 --expectSignal=1.0 -m 120 -t -1
combineTool.py -M Impacts -d final_cmb.root -m 120 -n t1 -o impacts.json
plotImpacts.py -i  impacts.json -o  impacts_exp_t1

#combineTool.py -M Impacts -d final_cmb.root --rMin 0.5 --rMax 1.5 --doInitialFit --allPars --expectSignal=1.0 -n t1 -m 120 
#combineTool.py -M Impacts -d final_cmb.root -o impacts.json --rMin 0.5 --rMax 1.5 --doFits -n t1 --expectSignal=1.0 -m 120 
#combineTool.py -M Impacts -d final_cmb.root -m 120 -n t1 -o impacts.json
#plotImpacts.py -i  impacts.json -o  impacts_obs 
