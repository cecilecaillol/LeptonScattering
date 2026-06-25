if __name__ == "__main__":

    import ROOT
    import argparse

    is_control=1

    parser = argparse.ArgumentParser()
    parser.add_argument('--year')
    parser.add_argument('--directory')
    options = parser.parse_args()

    year4=options.year
    if options.year=="2016pre": year4="2016preVFP"
    if options.year=="2016post": year4="2016postVFP"

    postfixName=[""]

    nbhist=1 

    fZZ=ROOT.TFile(options.directory+"/ZZ4L.root","r")
    fWZ=ROOT.TFile(options.directory+"/WZ3LNu.root","r")
    fTTV=ROOT.TFile(options.directory+"/TTV.root","r")
    fWWW=ROOT.TFile(options.directory+"/WWW.root","r")
    fXG=ROOT.TFile(options.directory+"/XG.root","r")
    fData=ROOT.TFile(options.directory+"/Data.root","r")
    fout=ROOT.TFile(options.directory+"/nonprompt.root","recreate")

    ncat=9
    if is_control==0: 
       ncat=9
       nbhist=1

    for j in range(0,ncat):
       dir0=fout.mkdir("em3l_"+str(j))
       for k in range(0,nbhist):
          postfix=postfixName[k]

          hData=fData.Get("em3l_"+str(j)+"/data_obs").Clone()

          hPF=fData.Get("em3l_"+str(j)+"_anti1/data_obs"+postfix).Clone()
          hPF.Add(fWZ.Get("em3l_"+str(j)+"_anti1/WZ3LNu"),-1)
          hPF.Add(fZZ.Get("em3l_"+str(j)+"_anti1/ZZ4L"),-1)
          hPF.Add(fWWW.Get("em3l_"+str(j)+"_anti1/VVV"),-1)
          hPF.Add(fTTV.Get("em3l_"+str(j)+"_anti1/TTV"),-1)
          hPF.Add(fXG.Get("em3l_"+str(j)+"_anti1/VG"),-1)

          hFP=fData.Get("em3l_"+str(j)+"_anti2/data_obs"+postfix).Clone()
          hFP.Add(fWZ.Get("em3l_"+str(j)+"_anti2/WZ3LNu"),-1)
          hFP.Add(fZZ.Get("em3l_"+str(j)+"_anti2/ZZ4L"),-1)
          hFP.Add(fWWW.Get("em3l_"+str(j)+"_anti2/VVV"),-1)
          hFP.Add(fTTV.Get("em3l_"+str(j)+"_anti2/TTV"),-1)
          hFP.Add(fXG.Get("em3l_"+str(j)+"_anti2/VG"),-1)

          hFF=fData.Get("em3l_"+str(j)+"_anti0/data_obs"+postfix).Clone()
          hFF.Add(fWZ.Get("em3l_"+str(j)+"_anti0/WZ3LNu"),-1)
          hFF.Add(fZZ.Get("em3l_"+str(j)+"_anti0/ZZ4L"),-1)
          hFF.Add(fWWW.Get("em3l_"+str(j)+"_anti0/VVV"),-1)
          hFF.Add(fTTV.Get("em3l_"+str(j)+"_anti0/TTV"),-1)
          hFF.Add(fXG.Get("em3l_"+str(j)+"_anti0/VG"),-1)

          h0=hPF.Clone()
          h0.Add(hFP)
          h0.Add(hFF,-1)
          for l in range(1,h0.GetSize()):
             if h0.GetBinContent(l)<0: h0.SetBinContent(l,0)
          #if hFF.Integral()>(hPF.Integral()+hFP.Integral()): h0=hFF.Clone()

          hPPR=fData.Get("em3lR_"+str(j)+"/data_obs"+postfix).Clone()
          hPPR.Add(fWZ.Get("em3lR_"+str(j)+"/WZ3LNu"),-1)
          hPPR.Add(fZZ.Get("em3lR_"+str(j)+"/ZZ4L"),-1)
          hPPR.Add(fWWW.Get("em3lR_"+str(j)+"/VVV"),-1)
          hPPR.Add(fTTV.Get("em3lR_"+str(j)+"/TTV"),-1)
          hPPR.Add(fXG.Get("em3lR_"+str(j)+"/VG"),-1)

          hPFR=fData.Get("em3lR_"+str(j)+"_anti1/data_obs"+postfix).Clone()
          hPFR.Add(fWZ.Get("em3lR_"+str(j)+"_anti1/WZ3LNu"),-1)
          hPFR.Add(fZZ.Get("em3lR_"+str(j)+"_anti1/ZZ4L"),-1)
          hPFR.Add(fWWW.Get("em3lR_"+str(j)+"_anti1/VVV"),-1)
          hPFR.Add(fTTV.Get("em3lR_"+str(j)+"_anti1/TTV"),-1)
          hPFR.Add(fXG.Get("em3lR_"+str(j)+"_anti1/VG"),-1)

          hFPR=fData.Get("em3lR_"+str(j)+"_anti2/data_obs"+postfix).Clone()
          hFPR.Add(fWZ.Get("em3lR_"+str(j)+"_anti2/WZ3LNu"),-1)
          hFPR.Add(fZZ.Get("em3lR_"+str(j)+"_anti2/ZZ4L"),-1)
          hFPR.Add(fWWW.Get("em3lR_"+str(j)+"_anti2/VVV"),-1)
          hFPR.Add(fTTV.Get("em3lR_"+str(j)+"_anti2/TTV"),-1)
          hFPR.Add(fXG.Get("em3lR_"+str(j)+"_anti2/VG"),-1)

          hFFR=fData.Get("em3lR_"+str(j)+"_anti0/data_obs"+postfix).Clone()
          hFFR.Add(fWZ.Get("em3lR_"+str(j)+"_anti0/WZ3LNu"),-1)
          hFFR.Add(fZZ.Get("em3lR_"+str(j)+"_anti0/ZZ4L"),-1)
          hFFR.Add(fWWW.Get("em3lR_"+str(j)+"_anti0/VVV"),-1)
          hFFR.Add(fTTV.Get("em3lR_"+str(j)+"_anti0/TTV"),-1)
          hFFR.Add(fXG.Get("em3lR_"+str(j)+"_anti0/VG"),-1)

          h0R=hPFR.Clone()
          h0R.Add(hFPR)
          h0R.Add(hFFR,-1)
          for l in range(1,h0R.GetSize()):
             if h0R.GetBinContent(l)<0: h0R.SetBinContent(l,0)

          fout.cd()
          dir0.cd()
          if j==8 or j==6:
             h0R=hPPR.Clone()
             h0R.Scale(hData.Integral()/h0R.Integral())
             print(h0R.Integral())
          else:
             h0R.Scale(h0.Integral()/(0.001+h0R.Integral()))
          h0R.SetName("nonprompt"+postfix)
          print(h0R.Integral())
          h0R.Write()

