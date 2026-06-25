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
    c_run2_emuSS_nt0 = cmb.cp().bin(['run2_emuSS_nt0'])
    c_run2_emuSS_nt1OS = cmb.cp().bin(['run2_emuSS_nt1OS'])
    c_run2_emuSS_nt1SS = cmb.cp().bin(['run2_emuSS_nt1SS'])
    c_run2_emuSS_nt2 = cmb.cp().bin(['run2_emuSS_nt2'])
    c_run3_emuSS_nt0 = cmb.cp().bin(['run3_emuSS_nt0'])
    c_run3_emuSS_nt1OS = cmb.cp().bin(['run3_emuSS_nt1OS'])
    c_run3_emuSS_nt1SS = cmb.cp().bin(['run3_emuSS_nt1SS'])
    c_run3_emuSS_nt2 = cmb.cp().bin(['run3_emuSS_nt2'])

    print( r"""

\begin{tabular}{l|cccc|cccc}
\hline
& \multicolumn{4}{|c}{$\emuSS$ Run-2} & \multicolumn{4}{|c}{$\emuSS$ Run-3} \\
Process & 0 track & 1 OS track & 1 SS track & 2 tracks & 0 track & 1 OS track & 1 SS track & 2 tracks \\
""")
    print( r' Nonprompt & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ \\' % (
        c_run2_emuSS_nt0.cp().process(['nonprompt']).GetRate(), c_run2_emuSS_nt0.cp().process(['nonprompt']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1OS.cp().process(['nonprompt']).GetRate(), c_run2_emuSS_nt1OS.cp().process(['nonprompt']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1SS.cp().process(['nonprompt']).GetRate(), c_run2_emuSS_nt1SS.cp().process(['nonprompt']).GetUncertainty(*uargs),
        c_run2_emuSS_nt2.cp().process(['nonprompt']).GetRate(), c_run2_emuSS_nt2.cp().process(['nonprompt']).GetUncertainty(*uargs),
        c_run3_emuSS_nt0.cp().process(['nonprompt']).GetRate(), c_run3_emuSS_nt0.cp().process(['nonprompt']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1OS.cp().process(['nonprompt']).GetRate(), c_run3_emuSS_nt1OS.cp().process(['nonprompt']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1SS.cp().process(['nonprompt']).GetRate(), c_run3_emuSS_nt1SS.cp().process(['nonprompt']).GetUncertainty(*uargs),
        c_run3_emuSS_nt2.cp().process(['nonprompt']).GetRate(), c_run3_emuSS_nt2.cp().process(['nonprompt']).GetUncertainty(*uargs)),
        "\n",)

    print( r' WZ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ \\' % (
        c_run2_emuSS_nt0.cp().process(['WZ3LNu']).GetRate(), c_run2_emuSS_nt0.cp().process(['WZ3LNu']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1OS.cp().process(['WZ3LNu']).GetRate(), c_run2_emuSS_nt1OS.cp().process(['WZ3LNu']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1SS.cp().process(['WZ3LNu']).GetRate(), c_run2_emuSS_nt1SS.cp().process(['WZ3LNu']).GetUncertainty(*uargs),
        c_run2_emuSS_nt2.cp().process(['WZ3LNu']).GetRate(), c_run2_emuSS_nt2.cp().process(['WZ3LNu']).GetUncertainty(*uargs),
        c_run3_emuSS_nt0.cp().process(['WZ3LNu']).GetRate(), c_run3_emuSS_nt0.cp().process(['WZ3LNu']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1OS.cp().process(['WZ3LNu']).GetRate(), c_run3_emuSS_nt1OS.cp().process(['WZ3LNu']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1SS.cp().process(['WZ3LNu']).GetRate(), c_run3_emuSS_nt1SS.cp().process(['WZ3LNu']).GetUncertainty(*uargs),
        c_run3_emuSS_nt2.cp().process(['WZ3LNu']).GetRate(), c_run3_emuSS_nt2.cp().process(['WZ3LNu']).GetUncertainty(*uargs)),
        "\n",)

    print( r' ZZ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ \\' % (
        c_run2_emuSS_nt0.cp().process(['ZZ4L']).GetRate(), c_run2_emuSS_nt0.cp().process(['ZZ4L']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1OS.cp().process(['ZZ4L']).GetRate(), c_run2_emuSS_nt1OS.cp().process(['ZZ4L']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1SS.cp().process(['ZZ4L']).GetRate(), c_run2_emuSS_nt1SS.cp().process(['ZZ4L']).GetUncertainty(*uargs),
        c_run2_emuSS_nt2.cp().process(['ZZ4L']).GetRate(), c_run2_emuSS_nt2.cp().process(['ZZ4L']).GetUncertainty(*uargs),
        c_run3_emuSS_nt0.cp().process(['ZZ4L']).GetRate(), c_run3_emuSS_nt0.cp().process(['ZZ4L']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1OS.cp().process(['ZZ4L']).GetRate(), c_run3_emuSS_nt1OS.cp().process(['ZZ4L']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1SS.cp().process(['ZZ4L']).GetRate(), c_run3_emuSS_nt1SS.cp().process(['ZZ4L']).GetUncertainty(*uargs),
        c_run3_emuSS_nt2.cp().process(['ZZ4L']).GetRate(), c_run3_emuSS_nt2.cp().process(['ZZ4L']).GetUncertainty(*uargs)),
        "\n",)

    print( r' VVV & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ \\' % (
        c_run2_emuSS_nt0.cp().process(['VVV']).GetRate(), c_run2_emuSS_nt0.cp().process(['VVV']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1OS.cp().process(['VVV']).GetRate(), c_run2_emuSS_nt1OS.cp().process(['VVV']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1SS.cp().process(['VVV']).GetRate(), c_run2_emuSS_nt1SS.cp().process(['VVV']).GetUncertainty(*uargs),
        c_run2_emuSS_nt2.cp().process(['VVV']).GetRate(), c_run2_emuSS_nt2.cp().process(['VVV']).GetUncertainty(*uargs),
        c_run3_emuSS_nt0.cp().process(['VVV']).GetRate(), c_run3_emuSS_nt0.cp().process(['VVV']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1OS.cp().process(['VVV']).GetRate(), c_run3_emuSS_nt1OS.cp().process(['VVV']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1SS.cp().process(['VVV']).GetRate(), c_run3_emuSS_nt1SS.cp().process(['VVV']).GetUncertainty(*uargs),
        c_run3_emuSS_nt2.cp().process(['VVV']).GetRate(), c_run3_emuSS_nt2.cp().process(['VVV']).GetUncertainty(*uargs)),
        "\n",)

    print( r' VG & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ \\' % (
        c_run2_emuSS_nt0.cp().process(['VG']).GetRate(), c_run2_emuSS_nt0.cp().process(['VG']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1OS.cp().process(['VG']).GetRate(), c_run2_emuSS_nt1OS.cp().process(['VG']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1SS.cp().process(['VG']).GetRate(), c_run2_emuSS_nt1SS.cp().process(['VG']).GetUncertainty(*uargs),
        c_run2_emuSS_nt2.cp().process(['VG']).GetRate(), c_run2_emuSS_nt2.cp().process(['VG']).GetUncertainty(*uargs),
        c_run3_emuSS_nt0.cp().process(['VG']).GetRate(), c_run3_emuSS_nt0.cp().process(['VG']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1OS.cp().process(['VG']).GetRate(), c_run3_emuSS_nt1OS.cp().process(['VG']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1SS.cp().process(['VG']).GetRate(), c_run3_emuSS_nt1SS.cp().process(['VG']).GetUncertainty(*uargs),
        c_run3_emuSS_nt2.cp().process(['VG']).GetRate(), c_run3_emuSS_nt2.cp().process(['VG']).GetUncertainty(*uargs)),
        "\n",)

    print( r' WWDPS & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ \\' % (
        c_run2_emuSS_nt0.cp().process(['WWDPS']).GetRate(), c_run2_emuSS_nt0.cp().process(['WWDPS']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1OS.cp().process(['WWDPS']).GetRate(), c_run2_emuSS_nt1OS.cp().process(['WWDPS']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1SS.cp().process(['WWDPS']).GetRate(), c_run2_emuSS_nt1SS.cp().process(['WWDPS']).GetUncertainty(*uargs),
        c_run2_emuSS_nt2.cp().process(['WWDPS']).GetRate(), c_run2_emuSS_nt2.cp().process(['WWDPS']).GetUncertainty(*uargs),
        c_run3_emuSS_nt0.cp().process(['WWDPS']).GetRate(), c_run3_emuSS_nt0.cp().process(['WWDPS']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1OS.cp().process(['WWDPS']).GetRate(), c_run3_emuSS_nt1OS.cp().process(['WWDPS']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1SS.cp().process(['WWDPS']).GetRate(), c_run3_emuSS_nt1SS.cp().process(['WWDPS']).GetUncertainty(*uargs),
        c_run3_emuSS_nt2.cp().process(['WWDPS']).GetRate(), c_run3_emuSS_nt2.cp().process(['WWDPS']).GetUncertainty(*uargs)),
        "\n",)

    print( r' Total bkg. & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ & $%.1f \pm  %.1f$ \\' % (
        c_run2_emuSS_nt0.cp().backgrounds().GetRate(), c_run2_emuSS_nt0.cp().backgrounds().GetUncertainty(*uargs),
        c_run2_emuSS_nt1OS.cp().backgrounds().GetRate(), c_run2_emuSS_nt1OS.cp().backgrounds().GetUncertainty(*uargs),
        c_run2_emuSS_nt1SS.cp().backgrounds().GetRate(), c_run2_emuSS_nt1SS.cp().backgrounds().GetUncertainty(*uargs),
        c_run2_emuSS_nt2.cp().backgrounds().GetRate(), c_run2_emuSS_nt2.cp().backgrounds().GetUncertainty(*uargs),
        c_run3_emuSS_nt0.cp().backgrounds().GetRate(), c_run3_emuSS_nt0.cp().backgrounds().GetUncertainty(*uargs),
        c_run3_emuSS_nt1OS.cp().backgrounds().GetRate(), c_run3_emuSS_nt1OS.cp().backgrounds().GetUncertainty(*uargs),
        c_run3_emuSS_nt1SS.cp().backgrounds().GetRate(), c_run3_emuSS_nt1SS.cp().backgrounds().GetUncertainty(*uargs),
        c_run3_emuSS_nt2.cp().backgrounds().GetRate(), c_run3_emuSS_nt2.cp().backgrounds().GetUncertainty(*uargs)),
        "\n",)

    print( r' Signal & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ & $%.2f \pm  %.2f$ \\' % (
        c_run2_emuSS_nt0.cp().process(['signal']).GetRate(), c_run2_emuSS_nt0.cp().process(['signal']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1OS.cp().process(['signal']).GetRate(), c_run2_emuSS_nt1OS.cp().process(['signal']).GetUncertainty(*uargs),
        c_run2_emuSS_nt1SS.cp().process(['signal']).GetRate(), c_run2_emuSS_nt1SS.cp().process(['signal']).GetUncertainty(*uargs),
        c_run2_emuSS_nt2.cp().process(['signal']).GetRate(), c_run2_emuSS_nt2.cp().process(['signal']).GetUncertainty(*uargs),
        c_run3_emuSS_nt0.cp().process(['signal']).GetRate(), c_run3_emuSS_nt0.cp().process(['signal']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1OS.cp().process(['signal']).GetRate(), c_run3_emuSS_nt1OS.cp().process(['signal']).GetUncertainty(*uargs),
        c_run3_emuSS_nt1SS.cp().process(['signal']).GetRate(), c_run3_emuSS_nt1SS.cp().process(['signal']).GetUncertainty(*uargs),
        c_run3_emuSS_nt2.cp().process(['signal']).GetRate(), c_run3_emuSS_nt2.cp().process(['signal']).GetUncertainty(*uargs)),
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

