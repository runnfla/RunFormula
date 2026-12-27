//******************************************************
//  RunFormula Unit-aware Expression Scripting Engine
//  Optional Error Helper Add-on
//  Rev. 27.12.2026

//  Author: Alexander Torubarov
//  Contact: runfla@yandex.com

//  Filename: rferrhelper.inc

//  Copyright (C) 2026 Alexander Torubarov
//  Licensed under the MIT License.
//  See the LICENSE file in the project root
//  or a copy available at https://opensource.org
//  for full license information.
//******************************************************

// TODO -oRFla.ErrHelper -cRev.2026.00.00:

{$ifdef runfla_optface}

procedure RFPos2RowCol(PFla:PByte; Position:integer; out Row, Col:SizeInt);

{$endif}

{$ifdef runfla_optfunc}

procedure RFPos2RowCol(PFla:PByte; Position:integer; out Row, Col:SizeInt);
begin                                                     //DONE -oRFla.ErrHelper -cRev.2026.27.12: Proc RFPos2RowCol
  Row:=1;
  Col:=1;
  if PFla=nil then exit;
  repeat
    if Position=0 then exit;
    case PFla^ of
      0 : exit;
      $A, $D : begin
                  case PWord(PFla)^ of
                    $0A0D, $0D0A : if abs(Position)>1 then begin
                                     inc(PFla);
                                     dec(Position);
                                   end;
                  end;
                  inc(Row);
                  Col:=0;
                end;
    end;
    inc(PFla);
    dec(Position);
    inc(Col);
  until false;
end;

{$endif}

