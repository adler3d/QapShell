var fs=require("fs");

var pn="QapShell2";
var nn="QapShell3";
/*
var func=(ext)=>{
  var s=fs.readFileSync(pn+ext,"utf8");
  s=s.split(pn).join(nn);
  fs.writeFileSync(nn+ext,s,"utf8");
}*/

function func(ext) {
    var buf = fs.readFileSync(pn + ext);
    var from = Buffer.from(pn, "latin1");
    var to   = Buffer.from(nn, "latin1");
    // простая замена всех вхождений from на to
    var out = [];
    var i = 0;
    while (i < buf.length) {
        if (buf[i] === from[0] && buf.slice(i, i + from.length).equals(from)) {
            out.push(to);
            i += from.length;
        } else {
            out.push(buf.slice(i, i + 1));
            i += 1;
        }
    }
    fs.writeFileSync(nn + ext, Buffer.concat(out));
}

func(".sln");
fs.renameSync(pn,nn);
process.chdir(nn);

func(".cpp");
func(".vcxproj");
func(".vcxproj.filters");
func(".vcxproj.user");
process.chdir("..");
console.log("done");