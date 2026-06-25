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
    fXG=ROOT.TFile(options.directory+"/XG.root","r")
    fTTV=ROOT.TFile(options.directory+"/TTV.root","r")
    fWWW=ROOT.TFile(options.directory+"/WWW.root","r")
    fData=ROOT.TFile(options.directory+"/Data.root","r")
    fout=ROOT.TFile(options.directory+"/chargemisid.root","recreate")

    ncat=9
    if is_control==0: 
       ncat=9
       nbhist=1

    for j in range(0,ncat):
       dir0=fout.mkdir("em2l_"+str(j))

       for k in range(0,nbhist):
          postfix=postfixName[k]

          hOS=fData.Get("em2lOS_"+str(j)+"/data_obs"+postfix).Clone()
          hOS.Add(fWZ.Get("em2lOS_"+str(j)+"/WZ3LNu"),-1)
          hOS.Add(fZZ.Get("em2lOS_"+str(j)+"/ZZ4L"),-1)
          hOS.Add(fXG.Get("em2lOS_"+str(j)+"/VG"),-1)
          hOS.Add(fWWW.Get("em2lOS_"+str(j)+"/VVV"),-1)
          hOS.Add(fTTV.Get("em2lOS_"+str(j)+"/TTV"),-1)

          fout.cd()
          dir0.cd()
          hOS.SetName("chargemisid"+postfix)
          hOS.Write()


