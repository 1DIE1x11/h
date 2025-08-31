local a=loadstring(game:HttpGet('https://sirius.menu/rayfield'))()
local b=a:CreateWindow({Name="NUH HUB",LoadingTitle="Initializing NUH HUB...",LoadingSubtitle="by HAMSTER",Theme="AmberGlow",ConfigurationSaving={Enabled=true,FileName="NUH_HUB_Config"},Discord={Enabled=false},KeySystem=false})
local c=b:CreateTab("Walk & Jump")
c:CreateSlider({Name="WalkSpeed",Range={16,150},Increment=1,CurrentValue=16,Suffix="Speed",Callback=function(d)local e=game.Players.LocalPlayer local f=e.Character and e.Character:FindFirstChildOfClass("Humanoid") if f then f.WalkSpeed=d end end})
c:CreateButton({Name="Reset WalkSpeed",Callback=function()local e=game.Players.LocalPlayer local f=e.Character and e.Character:FindFirstChildOfClass("Humanoid") if f then f.WalkSpeed=16 end end})
c:CreateSlider({Name="JumpPower",Range={50,200},Increment=5,CurrentValue=50,Suffix="Power",Callback=function(d)local e=game.Players.LocalPlayer local f=e.Character and e.Character:FindFirstChildOfClass("Humanoid") if f then f.JumpPower=d end end})
c:CreateButton({Name="Reset JumpPower",Callback=function()local e=game.Players.LocalPlayer local f=e.Character and e.Character:FindFirstChildOfClass("Humanoid") if f then f.JumpPower=50 end end})
c:CreateSlider({Name="HipHeight",Range={0,20},Increment=0.1,CurrentValue=2,Suffix="Height",Callback=function(d)local e=game.Players.LocalPlayer local f=e.Character and e.Character:FindFirstChildOfClass("Humanoid") if f then f.HipHeight=d end end})
c:CreateButton({Name="Reset HipHeight",Callback=function()local e=game.Players.LocalPlayer local f=e.Character and e.Character:FindFirstChildOfClass("Humanoid") if f then f.HipHeight=2 end end})

local g=b:CreateTab("Fly")
local h,i,j
g:CreateButton({Name="Toggle Fly (E Key)",Callback=function()local k=game.Players.LocalPlayer local l=k.Character or k.CharacterAdded:Wait() local m=l:WaitForChild("HumanoidRootPart") local n=game:GetService("UserInputService") h=not h if h then i=Instance.new("BodyVelocity",m) i.MaxForce=Vector3.new(1e6,1e6,1e6) j=game:GetService("RunService").Heartbeat:Connect(function() i.Velocity=k:GetMouse().Hit.LookVector*50 end) n.InputBegan:Connect(function(o)if o.KeyCode==Enum.KeyCode.E and h then h=false i:Destroy() j:Disconnect() a:Notify({Title="Fly",Content="Fly disabled",Duration=3}) end end) a:Notify({Title="Fly",Content="Fly enabled; press E to disable",Duration=3}) end end})
g:CreateButton({Name="Stop Fly",Callback=function() h=false if i then i:Destroy() end if j then j:Disconnect() end a:Notify({Title="Fly",Content="Fly stopped",Duration=3}) end})

local p=b:CreateTab("Visuals")
local q,r=false,nil
local s,t=false,{}
p:CreateButton({Name="Toggle Noclip",Callback=function() q=not q local u=game.Players.LocalPlayer if q then r=game:GetService("RunService").Stepped:Connect(function() if u.Character then for _,v in ipairs(u.Character:GetDescendants()) do if v:IsA("BasePart") then v.CanCollide=false end end end end) a:Notify({Title="Noclip",Content="Enabled",Duration=3}) else if r then r:Disconnect() end a:Notify({Title="Noclip",Content="Disabled",Duration=3}) end end})
p:CreateButton({Name="Toggle ESP (Players)",Callback=function() t=not t local u=game.Players.LocalPlayer if t then for _,v in ipairs(game.Players:GetPlayers()) do if v~=u and v.Character and v.Character:FindFirstChild("HumanoidRootPart") then local w=Instance.new("BoxHandleAdornment",v.Character) w.Adornee=v.Character w.AlwaysOnTop=true w.ZIndex=5 w.Size=Vector3.new(4,6,2) w.Color3=Color3.fromRGB(255,0,0) w.Transparency=0.5 table.insert(s,w) end end a:Notify({Title="ESP",Content="Enabled",Duration=3}) else for _,v in ipairs(s) do if v.Parent then v:Destroy() end end s={} a:Notify({Title="ESP",Content="Disabled",Duration=3}) end end})

local x=b:CreateTab("Simulator")
x:CreateToggle({Name="Anti AFK",CurrentValue=false,Callback=function(y) if y then local z=game.Players.LocalPlayer.Idled:Connect(function() game:GetService("VirtualUser"):ClickButton2(Vector2.new()) end) x:SetValue("Anti AFK",z) else local z=x:GetValue("Anti AFK") if z then z:Disconnect() end end end})
x:CreateToggle({Name="Invisible",CurrentValue=false,Callback=function(y)local u=game.Players.LocalPlayer if u.Character then for _,v in ipairs(u.Character:GetDescendants()) do if v:IsA("BasePart") or v:IsA("Decal") then v.Transparency=y and 1 or 0 if v:IsA("BasePart") then v.CanCollide=not y end end end end end})
x:CreateSlider({Name="Spin Speed",Range={0,50},Increment=1,CurrentValue=0,Callback=function(y)local aa=game:GetService("RunService") if y>0 then aa:BindToRenderStep("Spin",Enum.RenderPriority.Camera.Value,function() local u=game.Players.LocalPlayer local ab=u.Character and u.Character:FindFirstChild("HumanoidRootPart") if ab then ab.CFrame=ab.CFrame*CFrame.Angles(0,math.rad(y),0) end end) else aa:UnbindFromRenderStep("Spin") end end})
x:CreateButton({Name="Teleport to Mouse",Callback=function() local u=game.Players.LocalPlayer local ac=u:GetMouse() if u.Character and u.Character:FindFirstChild("HumanoidRootPart") then u.Character.HumanoidRootPart.CFrame=CFrame.new(ac.Hit.p+Vector3.new(0,5,0)) end end})
x:CreateButton({Name="Kill All NPCs",Callback=function() for _,v in ipairs(workspace:GetDescendants()) do local ad=v:FindFirstChildOfClass("Humanoid") if ad and not game.Players:GetPlayerFromCharacter(v.Parent) then ad.Health=0 end end end})
x:CreateTextBox({Name="Target Player",PlaceholderText="Enter player name",Callback=function(y) x:SetValue("Target",y) end})
x:CreateButton({Name="Freeze Target",Callback=function() local ae=x:GetValue("Target") local af=game.Players:FindFirstChild(ae) if af and af.Character and af.Character:FindFirstChild("HumanoidRootPart") then local ag=Instance.new("BodyPosition",af.Character.HumanoidRootPart) ag.Position=af.Character.HumanoidRootPart.Position ag.MaxForce=Vector3.new(1e6,1e6,1e6) end end})

a:Notify({Title="NUH HUB",Content="All features loaded successfully!",Duration=4})
