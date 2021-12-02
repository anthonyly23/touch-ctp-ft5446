# Empty Asset Repo

All Infineon firmware that is delivered to GitHub (middleware, BSPs and code examples) is continuously uploaded to staging GitLab repositories at [http://devops-git.aus.cypress.com/repo-staging](http://git-ore.aus.cypress.com/repo-staging)

For new assets, the current repo [http://devops-git.aus.cypress.com/repo-staging/asset-template](http://git-ore.aus.cypress.com/repo-staging/asset-template) should be used as a template to create and initialize the new repo and its settings.

1. Navigate to [http://devops-git.aus.cypress.com/repo-staging](http://git-ore.aus.cypress.com/repo-staging) 

2. Click on **New Project.** Click on **Import Project** tab. Click on **Repo by URL** 

3. In **Git repository URL** enter (notice the .git at end of URL): `http://devops-git.aus.cypress.com/repo-staging/asset-template.git`

4. In **Project name** and **Project slug**, enter the CE’s repo name, example: mtb-example-psoc6-hello-world

5. In **Project description** enter the URL of the development repo, for example: [https://devops-git.aus.cypress.com/wpp/ce/mtb/mtb-example-psoc6-hello-world](https://git-ore.aus.cypress.com/wpp/ce/mtb/mtb-example-psoc6-hello-world)

6. Change **Visibility Level** to Public.

7. Click **Create Project**. This completes the repo creation. All required repo settings are imported from the asset-template.

Ideally, nothing else will ever need to be done in this repo. Any changes to content in this repo will be done by the CI script executing in the development repo
