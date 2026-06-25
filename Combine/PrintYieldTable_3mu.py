import CombineHarvester.CombineTools.ch as ch
import ROOT
import math

ROOT.PyConfig.IgnoreCommandLineOptions = True
ROOT.gROOT.SetBatch(ROOT.kTRUE)
ROOT.gSystem.Load('libHiggsAnalysisCombinedLimit')

fin = ROOT.TFile('final_cmb.root')
wsp = fin.Get('w')

cmb = ch.CombineHarvester()
cmb.SetFlag("workspaces-use-clone", True)
ch.ParseCombineWorkspace(cmb, wsp, 'ModelConfig', 'data_obs', False)

mlf = ROOT.TFile('fitDiagnosticsTest_cmb.root')
rfr = mlf.Get('fit_b')

def AddSystQuad(a,b):
    a2 = math.pow(a, 2.) 
    b2 = math.pow(b, 2.)
    x  = a2 + b2 
    quad =  math.sqrt(x)
    return quad

def PrintTables(cmb, uargs):
    c_run2_mmm = cmb.cp().bin(['run2_mmm'])
    c_run3_mmm = cmb.cp().bin(['run3_mmm'])

    print( r"""

\begin{tabular}{l|cc}
\hline
Process & $\mumumu$ Run-2 & $\mumumu$ Run-3 \\
""")
    print( r' Nonprompt & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$  \\' % (
        c_run2_mmm.cp().process(['nonprompt']).GetRate(), c_run2_mmm.cp().process(['nonprompt']).GetUncertainty(*uargs),
        c_run3_mmm.cp().process(['nonprompt']).GetRate(), c_run3_mmm.cp().process(['nonprompt']).GetUncertainty(*uargs)),
        "\n",)

    print( r' WZ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$  \\' % (
        c_run2_mmm.cp().process(['WZ3LNu']).GetRate(), c_run2_mmm.cp().process(['WZ3LNu']).GetUncertainty(*uargs),
        c_run3_mmm.cp().process(['WZ3LNu']).GetRate(), c_run3_mmm.cp().process(['WZ3LNu']).GetUncertainty(*uargs)),
        "\n",)

    print( r' ZZ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$  \\' % (
        c_run2_mmm.cp().process(['ZZ4L']).GetRate(), c_run2_mmm.cp().process(['ZZ4L']).GetUncertainty(*uargs),
        c_run3_mmm.cp().process(['ZZ4L']).GetRate(), c_run3_mmm.cp().process(['ZZ4L']).GetUncertainty(*uargs)),
        "\n",)

    print( r' VVV & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ \\' % (
        c_run2_mmm.cp().process(['VVV']).GetRate(), c_run2_mmm.cp().process(['VVV']).GetUncertainty(*uargs),
        c_run3_mmm.cp().process(['VVV']).GetRate(), c_run3_mmm.cp().process(['VVV']).GetUncertainty(*uargs)),
        "\n",)

    print( r' Total bkg. & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$  \\' % (
        c_run2_mmm.cp().backgrounds().GetRate(), c_run2_mmm.cp().backgrounds().GetUncertainty(*uargs),
        c_run3_mmm.cp().backgrounds().GetRate(), c_run3_mmm.cp().backgrounds().GetUncertainty(*uargs)),
        "\n",)

    print( r' Signal & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$  \\' % (
        c_run2_mmm.cp().process(['signal']).GetRate(), c_run2_mmm.cp().process(['signal']).GetUncertainty(*uargs),
        c_run3_mmm.cp().process(['signal']).GetRate(), c_run3_mmm.cp().process(['signal']).GetUncertainty(*uargs)),
        "\n",)


    #print( r' Total & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$  \\' % (
    #    c_run2_emuSS_nt0.cp().process(['GGTT','ZTT','Fake','GGWW','VV','Top','failing']).GetRate(), c_run2_emuSS_nt0.cp().process(['GGTT','ZTT','Fake','GGWW','VV','Top','failing']).GetUncertainty(*uargs),
    #    c_run2_emuSS_nt2.cp().process(['GGTT','ZTT','Fake','GGWW','VV','Top','failing']).GetRate(), c_run2_emuSS_nt2.cp().process(['GGTT','ZTT','Fake','GGWW','VV','Top','failing']).GetUncertainty(*uargs)),"\n",)

    #print( r'Observed & %.0f & %.0f \\' % (
    #    c_run2_emuSS_nt0.cp().GetObservedRate(),
    #    c_run2_emuSS_nt2.cp().GetObservedRate()),"\n",)

    print( r"""
\end{tabular}""")

print( 'Pre-fit tables:')
PrintTables(cmb, tuple())

cmb.UpdateParameters(rfr)

#print( 'Post-fit tables:\n\n')
#PrintTables(cmb, (rfr, 500))

