var fs=require('fs');
var main=nd=>{
  var s=fs.readFileSync("vm_x64_with_eval.cpp")+"";
  let pd=("  // t_cmd::t_");
  let q=s.split("\n");
    
  var mk_struct=(str,type)=>{
    var p=str.split("(");
    var func=p[0].split("void ")[1];
    var params=p[1].split(")")[0].split(",");
    var cn="t_"+func;
    var ftr=(str,sep)=>{
      var arr=str.split(sep);
      var t=arr[0];var c="const ";
      var cref=t.includes(c);
      var type=cref?t.split(c)[1]:t;
      return {cref,val:false,type,name:arr[1],str,sep};
    }
    var ftv=(str,sep)=>{
      var arr=str.split(sep);
      return {cref:false,val:true,type:arr[0],name:arr[1],str,sep};
    }
    var pp=e=>{
      var rv=e.includes("&")?ftr(e,"&"):ftv(e," ");
      rv.field_decl=rv.type+" "+rv.name+";";
      rv.mut=!rv.cref&&!rv.val;
      return rv;
    }
    var cf=x=>x+"("+x+")";
    params=params.filter(e=>e.length);    
    var parr=params.map(pp);
    var nmarr=parr.filter(e=>!e.mut);
    var marr=parr.filter(e=>e.mut);
    var def_ctor=cn+"(){}";
    var our_ctor=!nmarr.length?"":cn+"("+nmarr.map(e=>e.str).join(",")+"):"+nmarr.map(e=>cf(e.name)).join(",")+"{}";
    var ctors=def_ctor+our_ctor;
    var sct="static const size_t type="+type+";";
    var s="struct "+cn+"{"+nmarr.map(e=>e.field_decl).join("")+ctors+sct+"};";
    return {sn:cn,cn,parr,params,s,type,func,marr,nmarr};
  };
  
  var type_id=0;
  var tarr=[];
  let out=q.map((line,i)=>{
    if(!line.includes(pd))return {p:false,s:line};
    let parts=line.split(pd);
    let ex=q[i+1];
    let rv=mk_struct(ex,type_id);
    type_id++;
    var out={p:true,s:rv.s};
    tarr.push(rv);
    return out;
  }).
    filter(e=>e.p).
    map(e=>"  "+e.s);


  var carr=tarr.map(e=>(
    "void commit(const t_cmd::"+e.cn+"&ref){"+
    "t_cmd cmd;cmd.f"+e.type+"=ref;cmd.type=ref.type;commit(cmd);}"
  )).join("\n");
  
  var earr=tarr/*.filter(e=>!e.marr.length)*/.map(e=>(
    "void exec(const t_cmd::"+e.cn+"&ref){"+e.func+"("+e.nmarr.map(e=>"ref."+e.name).join(",")+");}"
  )).join("\n");

  var farr=tarr.filter(e=>e.marr.length).map(st=>(
    "void "+st.func+"("+st.nmarr.map(e=>e.str).join(",")+"){"+
    st.marr.map(e=>e.field_decl).join("")+
    st.func+"("+st.parr.map(e=>e.name).join(",")+");}"
  )).join("\n");
  
  var mexec_arr=tarr.filter(e=>e.marr.length).map(st=>(
    "void exec(const t_cmd::"+st.sn+"&ref,"+st.marr.map(e=>e.str).join(",")+"){"+
    st.func+"("+st.parr.map(e=>(e.mut?"":"ref.")+e.name).join(",")+");}"
  )).join("\n");  

  var cm_arr=tarr.filter(e=>e.marr.length).map(st=>(
    "void commit(const t_cmd::"+st.sn+"&ref,"+st.marr.map(e=>e.str).join(",")+"){"+
    "t_cmd cmd;cmd.f"+st.type+"=ref;cmd.type=ref.type;commit_only(cmd);exec(ref,"+st.marr.map(e=>e.name).join(",")+");}"
  )).join("\n");
  
  var impl=(
    "struct t_cmd{\n"+
    out.join("\n")+"\n\n"+
    "  size_t type=0;\n"+
    tarr.map(e=>"  "+e.cn+" f"+e.type+";").join("\n")+"\n\n"+
    "  t_backup backup;\n};\n"+
    carr+"\n\n"+
    earr+"\n\n"+
    farr+"\n\n"+
    mexec_arr+"\n\n"+
    cm_arr+"\n\n"+
    "void exec(const t_cmd&ref){\n"+
    "  switch(ref.type){\n"+
    tarr.map(e=>"    case "+e.type+":{exec(ref.f"+e.type+");return;}\n").join("")+
    "  }\n"+
    "  QapNoWay();\n"+
    "}"+"\n\n"+
    ""
  );
  
  fs.writeFileSync("t_cmd_structs.gen.hpp",impl);
};
main();
/*

---
2021.06.09 17:03:31.524
---
2021.06.09 17:14:22.160
---
2021.06.09 22:42:02.256
---
2021.06.09 22:54:56.913

*/