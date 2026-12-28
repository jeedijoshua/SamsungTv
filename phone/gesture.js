"use strict";
function KantosGesture(dx,dy){const ax=Math.abs(dx),ay=Math.abs(dy);if(Math.max(ax,ay)<24||Math.max(ax,ay)<Math.min(ax,ay)*1.25)return "";return ax>ay?(dx>0?"right":"left"):(dy>0?"down":"up")}
function KantosTap(dx,dy,elapsed,swiped){return !swiped&&Math.hypot(dx,dy)<12&&elapsed<500}
