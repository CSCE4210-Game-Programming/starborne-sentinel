# Starborne Sentinel

If experiencing 'Cannot load xml' on import, change debugging directory at the top of the solution explorer

	- Click the wrench icon
	- Under 'Configuration Properties', click debugging
	- Under 'debugger to launch', it should be set to the local windows debugger
	- Change the 'Working Directory' by clicking on it and hitting browse
	- The default location of debugger defaults to the project directory, not the game directory where the assets of the game can be found

- **This is caused by constant import of the project from git because the files ignored from one machine does not transfer and defaults take their place**

# This is useful for people working on multiple machines