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
    fVG=ROOT.TFile(options.directory+"/XG.root","r")
    fTTV=ROOT.TFile(options.directory+"/TTV.root","r")
    fWWW=ROOT.TFile(options.directory+"/WWW.root","r")
    fData=ROOT.TFile(options.directory+"/Data.root","r")
    fout=ROOT.TFile(options.directory+"/nonprompt.root","recreate")

    ncat=9
    if is_control==0: 
       ncat=9
       nbhist=1

    for j in range(0,ncat):
       dir0=fout.mkdir("em2l_"+str(j))

       for k in range(0,nbhist):
          postfix=postfixName[k]

          hData =fData.Get("em2l_"+str(j)+"/data_obs"+postfix).Clone()
          hWZ =fWZ.Get("em2l_"+str(j)+"/WZ3LNu"+postfix).Clone()
          hVG =fVG.Get("em2l_"+str(j)+"/VG"+postfix).Clone()

          hPF=fData.Get("em2l_"+str(j)+"_anti1/data_obs"+postfix).Clone()
          hPF.Add(fWZ.Get("em2l_"+str(j)+"_anti1/WZ3LNu"),-1)
          hPF.Add(fZZ.Get("em2l_"+str(j)+"_anti1/ZZ4L"),-1)
          hPF.Add(fVG.Get("em2l_"+str(j)+"_anti1/VG"),-1)
          hPF.Add(fWWW.Get("em2l_"+str(j)+"_anti1/VVV"),-1)
          hPF.Add(fTTV.Get("em2l_"+str(j)+"_anti1/TTV"),-1)

          hFP=fData.Get("em2l_"+str(j)+"_anti2/data_obs"+postfix).Clone()
          hFP.Add(fWZ.Get("em2l_"+str(j)+"_anti2/WZ3LNu"),-1)
          hFP.Add(fZZ.Get("em2l_"+str(j)+"_anti2/ZZ4L"),-1)
          hFP.Add(fVG.Get("em2l_"+str(j)+"_anti2/VG"),-1)
          hFP.Add(fWWW.Get("em2l_"+str(j)+"_anti2/VVV"),-1)
          hFP.Add(fTTV.Get("em2l_"+str(j)+"_anti2/TTV"),-1)

          hFF=fData.Get("em2l_"+str(j)+"_anti0/data_obs"+postfix).Clone()
          hFF.Add(fWZ.Get("em2l_"+str(j)+"_anti0/WZ3LNu"),-1)
          hFF.Add(fZZ.Get("em2l_"+str(j)+"_anti0/ZZ4L"),-1)
          hFF.Add(fVG.Get("em2l_"+str(j)+"_anti0/VG"),-1)
          hFF.Add(fWWW.Get("em2l_"+str(j)+"_anti0/VVV"),-1)
          hFF.Add(fTTV.Get("em2l_"+str(j)+"_anti0/TTV"),-1)

          h0=hPF.Clone()
          h0.Add(hFP)
          h0.Add(hFF,-1)

          hPPR=fData.Get("em2lR_"+str(j)+"/data_obs"+postfix).Clone()
          hPPR.Add(fWZ.Get("em2lR_"+str(j)+"/WZ3LNu"),-1)
          hPPR.Add(fZZ.Get("em2lR_"+str(j)+"/ZZ4L"),-1)
          hPPR.Add(fVG.Get("em2lR_"+str(j)+"/VG"),-1)
          hPPR.Add(fWWW.Get("em2lR_"+str(j)+"/VVV"),-1)
          hPPR.Add(fTTV.Get("em2lR_"+str(j)+"/TTV"),-1)

          hPPR0=fData.Get("em2lR_0/data_obs"+postfix).Clone()
          hPPR0.Add(fWZ.Get("em2lR_0/WZ3LNu"),-1)
          hPPR0.Add(fZZ.Get("em2lR_0/ZZ4L"),-1)
          hPPR0.Add(fVG.Get("em2lR_0/VG"),-1)
          hPPR0.Add(fWWW.Get("em2lR_0/VVV"),-1)
          hPPR0.Add(fTTV.Get("em2lR_0/TTV"),-1)

          hPPR2=fData.Get("em2lR_2/data_obs"+postfix).Clone()
          hPPR2.Add(fWZ.Get("em2lR_2/WZ3LNu"),-1)
          hPPR2.Add(fZZ.Get("em2lR_2/ZZ4L"),-1)
          hPPR2.Add(fVG.Get("em2lR_2/VG"),-1)
          hPPR2.Add(fWWW.Get("em2lR_2/VVV"),-1)
          hPPR2.Add(fTTV.Get("em2lR_2/TTV"),-1)

          hPFR=fData.Get("em2lR_"+str(j)+"_anti1/data_obs"+postfix).Clone()
          hPFR.Add(fWZ.Get("em2lR_"+str(j)+"_anti1/WZ3LNu"),-1)
          hPFR.Add(fZZ.Get("em2lR_"+str(j)+"_anti1/ZZ4L"),-1)
          hPFR.Add(fVG.Get("em2lR_"+str(j)+"_anti1/VG"),-1)
          hPFR.Add(fWWW.Get("em2lR_"+str(j)+"_anti1/VVV"),-1)
          hPFR.Add(fTTV.Get("em2lR_"+str(j)+"_anti1/TTV"),-1)

          hFPR=fData.Get("em2lR_"+str(j)+"_anti2/data_obs"+postfix).Clone()
          hFPR.Add(fWZ.Get("em2lR_"+str(j)+"_anti2/WZ3LNu"),-1)
          hFPR.Add(fZZ.Get("em2lR_"+str(j)+"_anti2/ZZ4L"),-1)
          hFPR.Add(fVG.Get("em2lR_"+str(j)+"_anti2/VG"),-1)
          hFPR.Add(fWWW.Get("em2lR_"+str(j)+"_anti2/VVV"),-1)
          hFPR.Add(fTTV.Get("em2lR_"+str(j)+"_anti2/TTV"),-1)

          hFFR=fData.Get("em2lR_"+str(j)+"_anti0/data_obs"+postfix).Clone()
          hFFR.Add(fWZ.Get("em2lR_"+str(j)+"_anti0/WZ3LNu"),-1)
          hFFR.Add(fZZ.Get("em2lR_"+str(j)+"_anti0/ZZ4L"),-1)
          hFFR.Add(fVG.Get("em2lR_"+str(j)+"_anti0/VG"),-1)
          hFFR.Add(fWWW.Get("em2lR_"+str(j)+"_anti0/VVV"),-1)
          hFFR.Add(fTTV.Get("em2lR_"+str(j)+"_anti0/TTV"),-1)

          h0R=hPFR.Clone()
          h0R.Add(hFPR)
          h0R.Add(hFFR,-1)
   
	  #for k in range(1,hPF.GetSize()):
	  #   if hPF.GetBinContent(k)+hFP.GetBinContent(k)<hFF.GetBinContent(k): h0.SetBinContent(k,hFF.GetBinContent(k))

          fout.cd()
          dir0.cd()
          #if j==8 or j==7 or j<=8:
          #   h0R=hPPR.Clone()
          #   h0R.Scale((hData.Integral()-hWZ.Integral()-hVG.Integral())/(h0R.Integral()+0.0001)) #FIXME
          #   print(h0R.Integral())
          #else:
          #   h0R.Scale(h0.Integral()/(h0R.Integral()+0.01))
          #h0R.SetName("fake"+postfix)
          #print(h0R.Integral())
          #h0R.Write()

          h0R = hPPR2.Clone()
          h0R.Scale((hData.Integral()-hWZ.Integral()-hVG.Integral())/(h0R.Integral()+0.0001))
          h0R.SetName("fake"+postfix)
          h0R.Write()

          h0RUp = hPPR0.Clone()
          h0RUp.Scale((hData.Integral()-hWZ.Integral()-hVG.Integral())/(h0RUp.Integral()+0.0001))
          h0RUp.SetName("fakeUp")
          h0RUp.Write()

          h0RDown = h0R.Clone()
          h0RDown.SetName("fakeDown")
          h0RDown.Write()


