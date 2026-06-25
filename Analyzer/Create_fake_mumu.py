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
    #fZG=ROOT.TFile(options.directory+"/ZG.root","r")
    #fTTZ=ROOT.TFile(options.directory+"/TTZ.root","r")
    #fTTW=ROOT.TFile(options.directory+"/TTW.root","r")
    fWWW=ROOT.TFile(options.directory+"/WWW.root","r")
    fData=ROOT.TFile(options.directory+"/Data.root","r")
    fout=ROOT.TFile(options.directory+"/nonprompt.root","recreate")

    ncat=9
    if is_control==0: 
       ncat=9
       nbhist=1

    for j in range(0,ncat):
       dir0=fout.mkdir("mm2l_"+str(j))

       for k in range(0,nbhist):
          postfix=postfixName[k]

          hData=fData.Get("mm2l_"+str(j)+"/data_obs"+postfix).Clone()
          hWZ=fWZ.Get("mm2l_"+str(j)+"/WZ3LNu"+postfix).Clone()
          hZZ=fZZ.Get("mm2l_"+str(j)+"/ZZ4L"+postfix).Clone()

          hPF=fData.Get("mm2l_"+str(j)+"_anti1/data_obs"+postfix).Clone()
          hPF.Add(fWZ.Get("mm2l_"+str(j)+"_anti1/WZ3LNu"),-1)
          hPF.Add(fZZ.Get("mm2l_"+str(j)+"_anti1/ZZ4L"),-1)
          #hPF.Add(fZG.Get("mm2l_"+str(j)+"_anti1/VG"),-1)
          hPF.Add(fWWW.Get("mm2l_"+str(j)+"_anti1/VVV"),-1)
          #hPF.Add(fTTZ.Get("mm2l_"+str(j)+"_anti1/TTV"),-1)
          #hPF.Add(fTTW.Get("mm2l_"+str(j)+"_anti1/TTV"),-1)

          hFP=fData.Get("mm2l_"+str(j)+"_anti2/data_obs"+postfix).Clone()
          hFP.Add(fWZ.Get("mm2l_"+str(j)+"_anti2/WZ3LNu"),-1)
          hFP.Add(fZZ.Get("mm2l_"+str(j)+"_anti2/ZZ4L"),-1)
          #hFP.Add(fZG.Get("mm2l_"+str(j)+"_anti2/VG"),-1)
          hFP.Add(fWWW.Get("mm2l_"+str(j)+"_anti2/VVV"),-1)
          #hFP.Add(fTTZ.Get("mm2l_"+str(j)+"_anti2/TTV"),-1)
          #hFP.Add(fTTW.Get("mm2l_"+str(j)+"_anti2/TTV"),-1)

          hFF=fData.Get("mm2l_"+str(j)+"_anti0/data_obs"+postfix).Clone()
          hFF.Add(fWZ.Get("mm2l_"+str(j)+"_anti0/WZ3LNu"),-1)
          hFF.Add(fZZ.Get("mm2l_"+str(j)+"_anti0/ZZ4L"),-1)
          #hFF.Add(fZG.Get("mm2l_"+str(j)+"_anti0/VG"),-1)
          hFF.Add(fWWW.Get("mm2l_"+str(j)+"_anti0/VVV"),-1)
          #hFF.Add(fTTZ.Get("mm2l_"+str(j)+"_anti0/TTV"),-1)
          #hFF.Add(fTTW.Get("mm2l_"+str(j)+"_anti0/TTV"),-1)

          h0=hFF.Clone()
          print(hPF.Integral(),hFP.Integral(),hFF.Integral())
          #h0=hPF.Clone()
          #h0.Add(hFP)
          #h0.Add(hFF,-1)

          hPPR2=fData.Get("mm2lR_2/data_obs"+postfix).Clone()
          hPPR2.Add(fWZ.Get("mm2lR_2/WZ3LNu"),-1)
          hPPR2.Add(fZZ.Get("mm2lR_2/ZZ4L"),-1)
          hPPR2.Add(fWWW.Get("mm2lR_2/VVV"),-1)

          hPPR0=fData.Get("mm2lR_0/data_obs"+postfix).Clone()
          hPPR0.Add(fWZ.Get("mm2lR_0/WZ3LNu"),-1)
          hPPR0.Add(fZZ.Get("mm2lR_0/ZZ4L"),-1)
          hPPR0.Add(fWWW.Get("mm2lR_0/VVV"),-1)

          hPPR=fData.Get("mm2lR_"+str(j)+"/data_obs"+postfix).Clone()
          hPPR.Add(fWZ.Get("mm2lR_"+str(j)+"/WZ3LNu"),-1)
          hPPR.Add(fZZ.Get("mm2lR_"+str(j)+"/ZZ4L"),-1)
          #hPPR.Add(fZG.Get("mm2lR_"+str(j)+"/VG"),-1)
          hPPR.Add(fWWW.Get("mm2lR_"+str(j)+"/VVV"),-1)
          #hPPR.Add(fTTZ.Get("mm2lR_"+str(j)+"/TTV"),-1)
          #hPPR.Add(fTTW.Get("mm2lR_"+str(j)+"/TTV"),-1)

          hPFR=fData.Get("mm2lR_"+str(j)+"_anti1/data_obs"+postfix).Clone()
          hPFR.Add(fWZ.Get("mm2lR_"+str(j)+"_anti1/WZ3LNu"),-1)
          hPFR.Add(fZZ.Get("mm2lR_"+str(j)+"_anti1/ZZ4L"),-1)
          #hPFR.Add(fZG.Get("mm2lR_"+str(j)+"_anti1/VG"),-1)
          hPFR.Add(fWWW.Get("mm2lR_"+str(j)+"_anti1/VVV"),-1)
          #hPFR.Add(fTTZ.Get("mm2lR_"+str(j)+"_anti1/TTV"),-1)
          #hPFR.Add(fTTW.Get("mm2lR_"+str(j)+"_anti1/TTV"),-1)

          hFPR=fData.Get("mm2lR_"+str(j)+"_anti2/data_obs"+postfix).Clone()
          hFPR.Add(fWZ.Get("mm2lR_"+str(j)+"_anti2/WZ3LNu"),-1)
          hFPR.Add(fZZ.Get("mm2lR_"+str(j)+"_anti2/ZZ4L"),-1)
          #hFPR.Add(fZG.Get("mm2lR_"+str(j)+"_anti2/VG"),-1)
          hFPR.Add(fWWW.Get("mm2lR_"+str(j)+"_anti2/VVV"),-1)
          #hFPR.Add(fTTZ.Get("mm2lR_"+str(j)+"_anti2/TTV"),-1)
          #hFPR.Add(fTTW.Get("mm2lR_"+str(j)+"_anti2/TTV"),-1)

          hFFR=fData.Get("mm2lR_"+str(j)+"_anti0/data_obs"+postfix).Clone()
          hFFR.Add(fWZ.Get("mm2lR_"+str(j)+"_anti0/WZ3LNu"),-1)
          hFFR.Add(fZZ.Get("mm2lR_"+str(j)+"_anti0/ZZ4L"),-1)
          #hFFR.Add(fZG.Get("mm2lR_"+str(j)+"_anti0/VG"),-1)
          hFFR.Add(fWWW.Get("mm2lR_"+str(j)+"_anti0/VVV"),-1)
          #hFFR.Add(fTTZ.Get("mm2lR_"+str(j)+"_anti0/TTV"),-1)
          #hFFR.Add(fTTW.Get("mm2lR_"+str(j)+"_anti0/TTV"),-1)

          h0R=hFFR.Clone()
          #h0R=hPFR.Clone()
          #h0R.Add(hFPR)
          #h0R.Add(hFFR,-1)
   
	  #for k in range(1,hPF.GetSize()):
	  #   if hPF.GetBinContent(k)+hFP.GetBinContent(k)<hFF.GetBinContent(k): h0.SetBinContent(k,hFF.GetBinContent(k))

          fout.cd()
          dir0.cd()
          #if j==8 or j==7 or j<8: 
          #   h0R=hPPR.Clone()
          #   #h0R.Scale(0.1)
          #   h0R.Scale((hData.Integral()-hWZ.Integral()-hZZ.Integral())/h0R.Integral())
          #   print(h0R.Integral())
          #else:
          #   h0R.Scale(h0.Integral()/(h0R.Integral()+0.0001))
          h0R = hPPR2.Clone()
          h0R.Scale((hData.Integral()-hWZ.Integral()-hZZ.Integral())/h0R.Integral())
          h0R.SetName("fake"+postfix)
          h0R.Write()

          h0RUp = hPPR0.Clone()
          h0RUp.Scale((hData.Integral()-hWZ.Integral()-hZZ.Integral())/h0RUp.Integral())
          h0RUp.SetName("fakeUp")
          h0RUp.Write()

          h0RDown = h0R.Clone()
          h0RDown.SetName("fakeDown")
          h0RDown.Write()

          #if j==7: 
          #  dir1=fout.mkdir("mm2l_8")
          #  dir1.cd()
          #  h8=h0R.Clone()
          #  h_ratio=fData.Get("h_ptbalance_low")
          #  h_ratio.Add(fWZ.Get("h_ptbalance_low"))
          #  high=fData.Get("h_ptbalance_high")
          #  high.Add(fWZ.Get("h_ptbalance_high"))
          #  h_ratio.Divide(high)
          #  fconst = ROOT.TF1("fconst", "[0]", 0.2, 0.3)
          #  h_ratio.Fit(fconst,"R");
          #  sf=fconst.GetParameter(0)
          #  print sf
          #  h8.Scale(sf)
          #  h8.Write()


