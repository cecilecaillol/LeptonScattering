import ROOT


def poisson_errors(n, cl=0.6827):
    """
    Return asymmetric Poisson (Garwood) uncertainties
    for an observed count n.

    Parameters
    ----------
    n : float or int
        Observed number of events
    cl : float
        Confidence level (default = 68.27%)

    Returns
    -------
    (err_down, err_up)
    """

    alpha = 1.0 - cl

    if n < 0:
        raise ValueError("n must be >= 0")

    # Lower interval bound
    if n == 0:
        low = 0.0
    else:
        low = ROOT.Math.gamma_quantile(alpha / 2.0, n, 1.0)

    # Upper interval bound
    high = ROOT.Math.gamma_quantile_c(alpha / 2.0, n + 1.0, 1.0)

    err_down = n - low
    err_up = high - n

    return err_down, err_up

if __name__ == "__main__":

    import ROOT
    import argparse

    is_control=1

    parser = argparse.ArgumentParser()
    parser.add_argument('--year')
    parser.add_argument('--directory')
    options = parser.parse_args()

    period="run2"
    if options.year=="2022-preEE" or options.year=="2022-postEE" or options.year=="2023-preBPix" or options.year=="2023-postBPix" or options.year=="2024" or options.year=="2025" or options.year=="2026": period="run3"

    postfixName=[""]

    nbhist=1 

    fZZ=ROOT.TFile(options.directory+"/ZZ4L.root","r")
    fWZ=ROOT.TFile(options.directory+"/WZ3LNu.root","r")
    #fTTZ=ROOT.TFile(options.directory+"/TTZ.root","r")
    #fTTW=ROOT.TFile(options.directory+"/TTW.root","r")
    fWWW=ROOT.TFile(options.directory+"/WWW.root","r")
    #fZG=ROOT.TFile(options.directory+"/ZG.root","r")
    fData=ROOT.TFile(options.directory+"/Data.root","r")
    fout=ROOT.TFile(options.directory+"/nonprompt.root","recreate")

    ncat=9
    if is_control==0: 
       ncat=9
       nbhist=1

    for j in range(0,ncat):
       dir0=fout.mkdir("mm3l_"+str(j))

       for k in range(0,nbhist):
          postfix=postfixName[k]

          hPP=fData.Get("mm3l_"+str(j)+"/data_obs"+postfix).Clone()
          hPP.Add(fWZ.Get("mm3l_"+str(j)+"/WZ3LNu"),-1)
          hPP.Add(fZZ.Get("mm3l_"+str(j)+"/ZZ4L"),-1)

          hPF=fData.Get("mm3l_"+str(j)+"_anti1/data_obs"+postfix).Clone()
          hPF.Add(fWZ.Get("mm3l_"+str(j)+"_anti1/WZ3LNu"),-1)
          hPF.Add(fZZ.Get("mm3l_"+str(j)+"_anti1/ZZ4L"),-1)
          hPF.Add(fWWW.Get("mm3l_"+str(j)+"_anti1/VVV"),-1)

          hFP=fData.Get("mm3l_"+str(j)+"_anti2/data_obs"+postfix).Clone()
          hFP.Add(fWZ.Get("mm3l_"+str(j)+"_anti2/WZ3LNu"),-1)
          hFP.Add(fZZ.Get("mm3l_"+str(j)+"_anti2/ZZ4L"),-1)
          hFP.Add(fWWW.Get("mm3l_"+str(j)+"_anti2/VVV"),-1)

          hFF=fData.Get("mm3l_"+str(j)+"_anti0/data_obs"+postfix).Clone()
          hFF.Add(fWZ.Get("mm3l_"+str(j)+"_anti0/WZ3LNu"),-1)
          hFF.Add(fZZ.Get("mm3l_"+str(j)+"_anti0/ZZ4L"),-1)
          hFF.Add(fWWW.Get("mm3l_"+str(j)+"_anti0/VVV"),-1)

          h0=hPF.Clone()
          h0.Add(hFP)
          h0.Add(hFF,-1)
          for l in range(1,h0.GetSize()):
             if h0.GetBinContent(l)<0: h0.SetBinContent(l,0)
          #if hFF.Integral()>(hPF.Integral()+hFP.Integral()): h0=hFF.Clone()

          hPPR=fData.Get("mm3lR_"+str(j)+"/data_obs"+postfix).Clone()
          hPPR7=fData.Get("mm3lR_7/data_obs"+postfix).Clone()
          hPPRup=hPPR.Clone()
          hPPRdown = hPPR.Clone()
          for l in range(1,hPP.GetNbinsX()+1):
              hPPR.SetBinError(l,0)
              vdown, vup = poisson_errors(hPPR.GetBinContent(l))
              hPPRup.SetBinContent(l,hPPR.GetBinContent(l)+vup)
              hPPRdown.SetBinContent(l,hPPR.GetBinContent(l)-vdown)
              hPPRup.SetBinError(l,0)
              hPPRdown.SetBinError(l,0)
              if hPPR.GetBinContent(l)==0: hPPR.SetBinContent(l,0.01)

          hPFR=fData.Get("mm3lR_"+str(j)+"_anti1/data_obs"+postfix).Clone()
          hPFR.Add(fWZ.Get("mm3lR_"+str(j)+"_anti1/WZ3LNu"),-1)
          hPFR.Add(fZZ.Get("mm3lR_"+str(j)+"_anti1/ZZ4L"),-1)
          hPFR.Add(fWWW.Get("mm3lR_"+str(j)+"_anti1/VVV"),-1)

          hFPR=fData.Get("mm3lR_"+str(j)+"_anti2/data_obs"+postfix).Clone()
          hFPR.Add(fWZ.Get("mm3lR_"+str(j)+"_anti2/WZ3LNu"),-1)
          hFPR.Add(fZZ.Get("mm3lR_"+str(j)+"_anti2/ZZ4L"),-1)
          hFPR.Add(fWWW.Get("mm3lR_"+str(j)+"_anti2/VVV"),-1)

          hFFR=fData.Get("mm3lR_"+str(j)+"_anti0/data_obs"+postfix).Clone()
          hFFR.Add(fWZ.Get("mm3lR_"+str(j)+"_anti0/WZ3LNu"),-1)
          hFFR.Add(fZZ.Get("mm3lR_"+str(j)+"_anti0/ZZ4L"),-1)
          hFFR.Add(fWWW.Get("mm3lR_"+str(j)+"_anti0/VVV"),-1)

          h0R=hPFR.Clone()
          h0R.Add(hFPR)
          h0R.Add(hFFR,-1)
          for l in range(1,h0R.GetSize()):
             if h0R.GetBinContent(l)<0: h0R.SetBinContent(l,0)

          fout.cd()
          dir0.cd()
          h0R=hPPR.Clone()
          h0Rup=hPPRup.Clone()
          h0Rdown=hPPRdown.Clone()
          sf = hPP.Integral()/h0R.Integral()
          h0R.Scale(sf)
          h0Rup.Scale(sf)
          h0Rdown.Scale(sf)
          h0R.SetName("nonprompt"+postfix)
          h0R.Write()
          hu=hPPR7.Clone()
          hu.Scale(h0R.Integral()/hu.Integral())
          hu.SetName(f"nonprompt_CMS_SMP26008_nonprompt_3mu_{period}_noextratrackUp")
          hu.Write()
          hd=h0R.Clone()
          hd.SetName(f"nonprompt_CMS_SMP26008_nonprompt_3mu_{period}_noextratrackDown")
          hd.Write()

          n_bins = h0R.GetNbinsX()
          
          for ibin in range(1, n_bins + 1):
          
              # clone nominal as the base
              hUp = h0R.Clone()
              hDown = h0R.Clone()
          
              hUp.SetDirectory(0)
              hDown.SetDirectory(0)
          
              # replace ONLY bin ibin from the shifted histograms
              hUp.SetBinContent(ibin, h0Rup.GetBinContent(ibin))
              hDown.SetBinContent(ibin, h0Rdown.GetBinContent(ibin))
          
              # keep nominal errors unless you explicitly want shifted ones
              # (optional)
              hUp.SetBinError(ibin, h0Rup.GetBinError(ibin))
              hDown.SetBinError(ibin, h0Rdown.GetBinError(ibin))
          
              # naming
              base = f"nonprompt_CMS_SMP26008_nonprompt_3mu_{period}_stat_bin{ibin}"
          
              hUp.SetName(base + "Up")
              hDown.SetName(base + "Down")
          
              # write
              fout.cd()
              dir0.cd()
          
              hUp.Write()
              hDown.Write()




