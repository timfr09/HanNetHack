-- Korean translation of tut-1.lua
-- 튜토리얼 레벨 1 한국어 번역

local tut_ctrl_key = nil;
local tut_alt_key = nil;

function tut_key(command)
   local s = nh.eckey(command);
   local m = s:match("^^([A-Z])$"); -- ^X is Ctrl-X
   if (m ~= nil) then
      tut_ctrl_key = m;
      return "Ctrl-" .. m;
   end

   m = s:match("^M%-([A-Z])$"); -- M-X is Alt-X
   if (m ~= nil) then
      tut_alt_key = m;
      return "Alt-" .. m;
   end

   return s;
end

function tut_key_help(x, y)
   if (tut_ctrl_key ~= nil) then
      des.engraving({ coord = { x,y }, type = "engrave", text = "튜토리얼 밖에서는 Ctrl 조합을 '^" .. tut_ctrl_key .. "'처럼 표기합니다", degrade = false });
      tut_ctrl_key = nil;
   end
end

des.level_init({ style = "solidfill", fg = " " });
des.level_flags("mazelevel", "noflip",
                "nomongen", "nodeathdrops", "noautosearch");

des.map([[
---------------------------------------------------------------------------
|-.--|.......|......|..S....|.F.......|.............|........|............|
|.-..........|......|--|....|.F.....|.|S-------.....|.....................|
||.--|.......|..T......|....|.F.....|.|.......|.....|........|............|
||.|.|.......|......|-.|....|.F.....|.|.......|.....|---------............|
||.|.|.......|......||.|-.-----------.-.......|-S----.....................|
|-+-S---------..---.||........................|...|.......................|
|......|          |.-------------------.......|...|....--S----............|
|......|  ######  |.........|      |..S.......|...|....|.....|............|
|----.-| -+-   #  |.....---.|######+..|.......S...|....|.....|............|
|----+----.----+---.|.--|.|.|#     ------------...|....|.....F............|
|........|.|......|.|...F...|#  ........|.....+...|....|.....|............|
|.P......-S|......|------.---# .........|.....|...|....-------........----|
|..........|......+.|...|.|.S# ..--S-----.....|LLL|..................|..| |
|.W......---......|.|.|.|.|.|# ..|......|.....|LLL|..................|..--|
|....Z.L.S.F......|.|.|.|.---#   |......+.....|...|..................|..|.|
|........|--......|...|.....|####+......|.....|...+..................||...|
---------------------------------------------------------------------------
]]);


des.region(selection.area(01,01, 73, 16), "lit");

des.non_diggable();

des.teleport_region({ region = { 9,3, 9,3 } });

-- TODO:
--  - save (more of) hero state when entering

-- turn on some newbie-friendly options
nh.parse_config("OPTIONS=mention_walls");
nh.parse_config("OPTIONS=mention_decor");
nh.parse_config("OPTIONS=lit_corridor");

-- BUG? this sets the movement-hint engraving to HJKL or 4286 depending on
-- the setting of number_pad at the time the level is created, but it doesn't
-- change to match new value if the player uses 'm O' to change number_pad
-- while in the tutorial.
-- [Don't bother with a complex fix; a player who can use 'm O' doesn't need
-- the tutorial.]

local movekeys = tut_key("movewest") .. " " ..
   tut_key("movesouth") .. " " ..
   tut_key("movenorth") .. " " ..
   tut_key("moveeast");

local diagmovekeys = tut_key("movesouthwest") .. " " ..
   tut_key("movenortheast") .. " " ..
   tut_key("movesoutheast") .. " " ..
   tut_key("movenorthwest");

des.engraving({ coord = { 9,3 }, type = "engrave", text = movekeys .. " 키로 이동하세요", degrade = false });
des.engraving({ coord = { 5,2 }, type = "engrave", text = diagmovekeys .. " 키로 대각선 이동하세요", degrade = false });

if (u.role == "Knight") then
   des.engraving({ coord = { 12,1 }, type = "engrave", text = "기사는 '" .. tut_key("jump") .. "'로 점프할 수 있습니다", degrade = false });
end

--

des.engraving({ coord = { 2,4 }, type = "engrave", text = "일부 행동은 여러 번 시도해야 성공할 수 있습니다", degrade = false });
des.engraving({ coord = { 2,5 }, type = "engrave", text = "문 쪽으로 이동하면 문이 열립니다", degrade = false });
des.door({ coord = { 2,6 }, state = "closed" });

des.engraving({ coord = { 2,7 }, type = "engrave", text = "'" .. tut_key("close") .. "'로 문을 닫으세요", degrade = false });


--

des.engraving({ coord = { 4,5 }, type = "engrave", text = "마법 포털로 튜토리얼을 나갈 수 있습니다.", degrade = false });
des.trap({ type = "magic portal", coord = { 4,4 }, seen = true });

--

des.engraving({ coord = { 5,9 }, type = "engrave", text = "문이 잠겨 있습니다. '" .. tut_key("kick") .. "' 키를 눌러 문을 걷어차세요", degrade = false });
des.door({ coord = { 5,10 }, state = "locked" });

-- by default, kick is the first command that can be a ctrl-key combo
tut_key_help(6, 8);


des.engraving({ coord = { 5,12 }, type = "engrave", text = "'" .. tut_key("glance") .. "'로 지도를 둘러보세요. 끝내려면 ESC를 누르세요", degrade = false });

--

des.engraving({ coord = { 10,13 }, type = "engrave", text = "'" .. tut_key("search") .. "'로 비밀문을 찾으세요", degrade = false });

des.engraving({ coord = { 10,15 }, type = "engrave", text = "가짜 단서", degrade = false });

--

des.engraving({ coord = { 10,10 }, type = "engrave", text = "이 문 너머는 어두운 복도입니다", degrade = false });
des.door({ coord = { 10,9 }, state = percent(50) and "locked" or "closed" });
des.region(selection.match("#"), "unlit");
des.region(selection.match(" "), "unlit");
des.door({ coord = { 15,10 }, state = percent(50) and "locked" or "closed" });

--

des.engraving({ coord = { 15,11 }, type = "engrave", text = "주변에 함정이 네 개 있습니다. 찾아보세요", degrade = false });
local locs = { {14,11}, {14,12}, {15,12}, {16,12}, {16,11} };
shuffle(locs);
for i = 1, 4 do
   des.trap({ type = percent(50) and "sleep gas" or "board",
              coord = locs[i], victim = false });
end

des.engraving({ coord = { 15,15 }, type = "engrave", text = "일부 함정은 '" .. tut_key("untrap") .. "'로 해제할 수 있습니다", degrade = false });
des.trap({ coord = { 15,16 }, type = "web", spider_on_web = false });

--

des.door({ coord = { 18,13 }, state = "closed" });

des.engraving({ coord = { 19,13 }, type = "engrave", text = "'" .. tut_key("pickup") .. "'로 아이템을 주우세요", degrade = false });

local armor = (u.role == "Monk") and "leather gloves" or "leather armor";

des.object({ id = armor, spe = 0, buc = "cursed", coord = { 19,14} });

des.engraving({ coord = { 19,15 }, type = "engrave", text = "'" .. tut_key("wear") .. "'로 갑옷을 입으세요", degrade = false });

des.object({ id = "dagger", spe = 0, buc = "not-cursed", coord = { 21,15} });

des.engraving({ coord = { 21,14 }, type = "engrave", text = "'" .. tut_key("wield") .. "'로 무기를 장착하세요", degrade = false });


des.engraving({ coord = { 22,13 }, type = "engrave", text = "몬스터에게 다가가면 자동으로 공격합니다", degrade = false });

des.monster({ id = "lichen", coord = { 23,15 }, waiting = true, countbirth = false });

--

des.engraving({ coord = { 24,16 }, type = "engrave", text = "이제 기본 조작을 익혔습니다. 마법 포털로 튜토리얼을 나갈 수 있습니다.", degrade = false });

des.engraving({ coord = { 26,16 }, type = "engrave", text = "이 포털에 들어가면 튜토리얼이 끝납니다", degrade = false });
des.trap({ type = "magic portal", coord = { 27,16 }, seen = true });

--

des.engraving({ coord = { 25,13 }, type = "engrave", text = "바위를 향해 이동하면 밀 수 있습니다", degrade = false });
des.object({ id = "boulder", coord = {25,12} });

--

des.engraving({ coord = { 27,9 }, type = "engrave", text = "'" .. tut_key("takeoff") .. "'로 갑옷을 벗으세요", degrade = false });

--

des.object({ class = "?", id = "remove curse", buc = "blessed", coord = {23,11} })
des.engraving({ coord = { 22,11 }, type = "engrave", text = "일부 아이템은 게임을 새로 시작할 때마다 겉모습이 달라집니다", degrade = false });
des.engraving({ coord = { 23,11 }, type = "engrave", text = "스크롤을 주워 '" .. tut_key("read") .. "'로 읽은 뒤 갑옷을 다시 벗어 보세요", degrade = false });

--

des.engraving({ coord = { 19,10 }, type = "engrave", text = "또 다른 마법 포털입니다. 여기로도 튜토리얼을 나갈 수 있습니다", degrade = false });
des.trap({ type = "magic portal", coord = { 19,11 }, seen = true });

--

-- rock fall
des.object({ coord = {14, 5}, id = "rock", quantity = math.random(50,99) });
des.object({ coord = {15, 5}, id = "rock", quantity = math.random(10,30) });
des.object({ coord = {14, 4}, id = "rock", quantity = math.random(10,30) });
des.object({ coord = {15, 6}, id = "rock", quantity = math.random(30,60) });
des.object({ coord = {14, 6}, id = "rock", quantity = math.random(30,60) });
des.object({ coord = {14, 6}, id = "boulder" });

des.door({ coord = { 20,3 }, state = percent(50) and "open" or "closed" });

des.engraving({ coord = { 21,3 }, type = "engrave", text = "짐이 무거우면 느려집니다", degrade = false });
des.engraving({ coord = { 22,3 }, type = "engrave", text = "'" .. tut_key("drop") .. "'로 아이템을 내려놓으세요", degrade = false });
des.engraving({ coord = { 22,4 }, type = "engrave", text = "아이템 문자 앞에 수량을 입력하면 그만큼만 내려놓습니다", degrade = false });

--

des.monster({ id = "yellow mold", coord = { 26,2 }, waiting = true, countbirth = false });

des.engraving({ coord = { 25,5 }, type = "engrave", text = "'" .. tut_key("throw") .. "'로 아이템을 던지세요", degrade = false });

des.trap({ type = "magic portal", coord = { 21,1 }, seen = true });

--

des.monster({ id = "wolf", coord = { 29,2 }, peaceful = 0, waiting = true, countbirth = false });

des.engraving({ coord = { 37,4 }, type = "engrave", text = "돌멩이는 손으로 던질 때보다 투석기로 쏠 때 더 효과적입니다", degrade = false });

des.object({ coord = { 37,3 }, id = "sling", buc = "not-cursed", spe = 9 });
des.engraving({ coord = { 37,3 }, type = "engrave", text = "투석기를 손에 드세요", degrade = false });
des.engraving({ coord = { 36,1 }, type = "engrave", text = "'" .. tut_key("fire") .. "'로 준비한 탄환을 쏘세요", degrade = false });

des.engraving({ coord = { 35,4 }, type = "engrave", text = "'" .. tut_key("quiver") .. "'로 원거리 공격에 쓸 탄환을 준비하세요", degrade = false });

des.engraving({ coord = { 33,4 }, type = "engrave", text = "'" .. tut_key("wait") .. "'로 한 턴 대기하세요", degrade = false });


--

des.door({ coord = { 38,6 }, state = "closed" });

des.engraving({ coord = { 39,6 }, type = "engrave", text = "'" .. tut_key("loot") .. "'로 상자 안을 살펴보세요", degrade = false });

des.object({ coord = { 41,6 }, id = "large box", broken = true, trapped = false,
             contents = function(obj)
                des.object({ id = "secret door detection", class = "/", spe = 30 }); end
});
des.engraving({ coord = { 42,6 }, type = "engrave", text = "'" .. tut_key("tip") .. "'로 상자를 기울여 비울 수 있습니다", degrade = false });

des.engraving({ coord = { 45,6 }, type = "engrave", text = "'" .. tut_key("zap") .. "'로 마법 지팡이를 사용하세요", degrade = false });

--

des.door({ coord = { 35,9 }, state = "nodoor" });
des.engraving({ coord = { 34,9 }, type = "engrave", text = "'" .. tut_key("run") .. "'를 이동 키 앞에 붙이면 달릴 수 있습니다", degrade = false });

--

des.door({ coord = { 33,16 }, state = "nodoor" });
des.engraving({ coord = { 35,15 }, type = "engrave", text = "'" .. tut_key("travel") .. "'로 층을 가로질러 이동할 수 있습니다", degrade = false });

--

des.trap({ type = "magic portal", coord = { 27,14 }, seen = true });

--

des.engraving({ coord = { 48,1 }, type = "burn", text = "'" .. tut_key("eat") .. "'로 음식을 먹으세요", degrade = false });

des.object({ coord = { 50,3 }, id = "apple", buc = "not-cursed"  });
des.object({ coord = { 50,3 }, id = "candy bar", buc = "not-cursed"  });

des.object({ coord = { 50,3 }, id = "corpse", montype = "lichen", buc = "not-cursed" });

--

des.door({ coord = { 46,11 }, state = "closed" });

des.engraving({ coord = { 43,11 }, type = "burn", text = "'" .. tut_key("twoweapon") .. "'로 양손에 무기를 하나씩 들고 싸우세요", degrade = false });
des.object({ coord = { 43,13 }, id = "knife", buc = "uncursed" });
des.object({ coord = { 43,14 }, id = "dagger", buc = "blessed" });

des.engraving({ coord = { 43,16 }, type = "burn", text = "'" .. tut_key("swap") .. "'로 무기를 빠르게 교체하세요", degrade = false });

des.door({ coord = { 40,15 }, state = "random" });

--

des.object({ coord = { 48,7 }, id = "ring of levitation", buc = "not-cursed" });

des.engraving({ coord = { 48,10 }, type = "burn", text = "'" .. tut_key("puton") .. "'로 반지나 부적을 착용하세요", degrade = false });

des.engraving({ coord = { 48,16 }, type = "burn", text = "'" .. tut_key("remove") .. "'로 반지나 부적을 빼세요", degrade = false });

des.door({ coord = { 50,16 }, state = "closed" });


--

des.engraving({ coord = { 58,9 }, type = "burn", text = "'" .. tut_key("down") .. "'로 계단을 내려가세요", degrade = false });
des.stair({ dir = "down", coord = { 58,10 } });

--

-- one more ctrl-key help, if needed
tut_key_help(64, 4);

des.engraving({ coord = { 65,3 }, type = "burn", text = "공사 중", degrade = false });

des.trap({ type = "magic portal", coord = { 66,2 }, seen = true });

--

-- squeezing through small gaps

des.engraving({ coord = { 69,12 }, type = "burn", text = "통과할 수 없다면 짐을 줄여 보세요", degrade = false });
des.engraving({ coord = { 70,13 }, type = "burn", text = "'" .. tut_key("droptype") .. "'로 여러 아이템을 한꺼번에 내려놓을 수 있습니다", degrade = false });

-- try to squeeze over boulders, find a trap door

des.object({ id = "boulder", coord = {71,16} });
des.object({ id = "boulder", coord = {72,16} });
des.object({ id = "boulder", coord = {73,16} });
des.trap({ type = "trap door", coord = { 73,15 } });

--

des.engraving({ coord = { 61,2 }, type = "engrave", text = "주문 시전", degrade = false });
if (u.uenmax < 5) then
   -- TODO: make sure hero has enough Pw to cast the spell (5 pw) instead?
   -- TODO: this test is done at level creation. hero may have gained a level since then.
   -- TODO: ensure the first cast of this spell succeeds?
   des.engraving({ coord = { 60,2 }, type = "engrave", text = "주문을 시전할 마력이 부족합니다.", degrade = false });
end
des.engraving({ coord = { 59,2 }, type = "engrave", text = "'" .. tut_key("showspells") .. "'로 알고 있는 주문을 확인하세요", degrade = false });
des.engraving({ coord = { 57,2 }, type = "engrave", text = "'" .. tut_key("pickup") .. "'로 마법책을 주우세요", degrade = false });
des.object({ coord = { 57,2 }, id = "spellbook of light", buc = "blessed" });
des.engraving({ coord = { 55,2 }, type = "engrave", text = "'" .. tut_key("read") .. "'로 마법책을 읽으세요", degrade = false });
des.engraving({ coord = { 53,2 }, type = "engrave", text = "'" .. tut_key("cast") .. "'로 주문을 시전하세요", degrade = false });
des.region(selection.area(53,01, 60, 3), "unlit");

--

des.engraving({ coord = { 72,2 }, type = "engrave", text = "'" .. tut_key("quaff") .. "'로 물약을 마시세요", degrade = false });
des.object({ coord = { 72,2 }, id = "potion of object detection", buc = "blessed" });


----------------

-- entering and leaving tutorial _branch_ now handled by core
-- // nh.callback("cmd_before", "tutorial_cmd_before");
-- // nh.callback("level_enter", "tutorial_enter");
-- // nh.callback("level_leave", "tutorial_leave");
-- // nh.callback("end_turn", "tutorial_turn");

----------------

-- temporary stuff here
-- des.trap({ type = "magic portal", coord = { 9,5 }, seen = true });
-- des.trap({ type = "magic portal", coord = { 9,1 }, seen = true });
-- des.object({ id = "leather armor", spe = 0, coord = { 9,2} });

