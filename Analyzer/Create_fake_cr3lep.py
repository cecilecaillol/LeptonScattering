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
    #fWWW=ROOT.TFile(options.directory+"/WWW.root","r")
    fXG=ROOT.TFile(options.directory+"/XG.root","r")
    fData=ROOT.TFile(options.directory+"/Data.root","r")
    fout=ROOT.TFile(options.directory+"/nonprompt.root","recreate")

    ncat=10
    if is_control==0: 
       ncat=10
       nbhist=1

    for j in range(0,ncat):
       for k in range(0,nbhist):
          postfix=postfixName[k]

          hPF=fData.Get("cr3l_"+str(j)+"_anti1/data_obs"+postfix).Clone()
          hPF.Add(fWZ.Get("cr3l_"+str(j)+"_anti1/WZ3LNu"),-1)
          hPF.Add(fZZ.Get("cr3l_"+str(j)+"_anti1/ZZ4L"),-1)
          #hPF.Add(fWWW.Get("cr3l_"+str(j)+"_anti1/VVV"),-1)
          hPF.Add(fTTV.Get("cr3l_"+str(j)+"_anti1/TTV"),-1)
          hPF.Add(fXG.Get("cr3l_"+str(j)+"_anti1/VG"),-1)

          hFP=fData.Get("cr3l_"+str(j)+"_anti2/data_obs"+postfix).Clone()
          hFP.Add(fWZ.Get("cr3l_"+str(j)+"_anti2/WZ3LNu"),-1)
          hFP.Add(fZZ.Get("cr3l_"+str(j)+"_anti2/ZZ4L"),-1)
          #hFP.Add(fWWW.Get("cr3l_"+str(j)+"_anti2/VVV"),-1)
          hFP.Add(fTTV.Get("cr3l_"+str(j)+"_anti2/TTV"),-1)
          hFP.Add(fXG.Get("cr3l_"+str(j)+"_anti2/VG"),-1)

          hFF=fData.Get("cr3l_"+str(j)+"_anti0/data_obs"+postfix).Clone()
          hFF.Add(fWZ.Get("cr3l_"+str(j)+"_anti0/WZ3LNu"),-1)
          hFF.Add(fZZ.Get("cr3l_"+str(j)+"_anti0/ZZ4L"),-1)
          #hFF.Add(fWWW.Get("cr3l_"+str(j)+"_anti0/VVV"),-1)
          hFF.Add(fTTV.Get("cr3l_"+str(j)+"_anti0/TTV"),-1)
          hFF.Add(fXG.Get("cr3l_"+str(j)+"_anti0/VG"),-1)

          h0=hPF.Clone()
          h0.Add(hFP)
          h0.Add(hFF,-1)
          for l in range(1,h0.GetSize()):
             if h0.GetBinContent(l)<0: h0.SetBinContent(l,0)
          #if hFF.Integral()>(hPF.Integral()+hFP.Integral()): h0=hFF.Clone()

          fout.cd()
          h0.SetName("nonprompt"+postfix)
          dir0=fout.mkdir("cr3l_"+str(j))
          dir0.cd()
          h0.Write()

