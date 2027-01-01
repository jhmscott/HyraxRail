## Overview

Workflows are configured by creating YAML (\*.yml) files in the `.github/workflows` folder. This allows the automation of many CM/Dev ops tasks like generating documentation, [[Build|builds]] and running tests.

## Actions

Steps in your workflow can be re-used by creating actions under the `.github/actions` folder.

## Jobs

A workflow can define multiple jobs. Jobs are run in parallel by default, but can be serialized by using the `needs` key

```yaml
jobs: 
	build:
		name: Build
...
	deploy:
		name: Deploy
		needs: build
```

## Matrix

A matrix allows you to run multiple jobs with similar steps. The matrix is defined as follows:

```yaml
jobs: 
	build:
		name: Build on ${{ matrix.os }} (Node ${{ matrix.node }}) 
		runs-on: ${{ matrix.os }}
		strategy: 
		matrix: 
			os: [ubuntu-latest, windows-latest, macos-latest] 
			node: [18, 20, 22]
```

Github will create a job for each combination of values defined. In this case, that would be 9 jobs.

## Paths

Push and pull-request events support a paths filter, which allows you to only run the workflow if certain files change.

```yaml
push: 
	branches: [main] 
	paths: 
		- 'src/**' 
		- 'package.json'  
		- '!src/docs/**'
```

This can be used to avoid builds for documentation/config changes, or do only do documentation builds when the project file changes.