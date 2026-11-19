# Git class

'@<b>Git@</b>' class performs a git clone or pull operation. (implemented with libgit2, no git command installation is required.)

* ex.) clone
```lua
local git    = Git()
git.User     = "user_name"
git.Password = "12345678"

if git:Clone("https://testdrive-profiling-master/gitsome.git") == false then
	LOGE("Git clone is failed.")
else
	LOGI("Git clone is succedded.")
end
```
 
* ex.) pull
```lua
local git    = Git()
git.User     = "user_name"
git.Password = "12345678"

if git:Pull("gitsome") == false then
	LOGE("Git pull is failed.")
else
	LOGI("Git pull is succedded.")
end
```
 

## Git.User
Property : @<code:lua>Git.User@</code>

Specify the git user ID for authentication. Do not set it for @<code>anonymous@</code> access. \
If the remote repository requires authentication and '@<code:lua>Git.User@</code>' is empty, \
the user ID and password are asked on the console.
```lua
git.User = "user_name"
```

 
## Git.Password
Property : @<code:lua>Git.Password@</code>

Specify the git password (or personal access token) for authentication, used together with '@<code:lua>Git.User@</code>'.
```lua
git.Password = "12345678"
```

 
## Git:Clone
Function : @<code:lua>bool Git:Clone(sURL, sPath, sBranch)@</code>

Clones the remote repository '@<b>sURL@</b>' to the local path. Progress is displayed on the console.
* sURL : remote repository URL.
* sPath : (optional) local path to clone. If omitted, the repository name of the URL is used. (ex. "https://.../gitsome.git" -> "gitsome")
* sBranch : (optional) branch name to check out. If omitted, the default branch of the remote repository is used.
* Return : true if the clone is done. It fails if the target path is already existed.
```lua
local git = Git()
git:Clone("https://github.com/user/project.git", "work/project", "develop")
```

 
## Git:Pull
Function : @<code:lua>bool Git:Pull(sPath)@</code>

Fetches the 'origin' remote of the local repository '@<b>sPath@</b>' and merges it into the current branch. \
Only fast-forward merge is supported.
* sPath : local repository path.
* Return : true if the repository is updated or already up-to-date. If a fast-forward merge is not possible (local commits exist), a warning is displayed and false is returned.
