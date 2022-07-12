# Empty Asset Repo

All Infineon firmware that is delivered to GitHub (middleware, BSPs and code examples) is continuously uploaded to staging GitLab repositories at [https://gitlab.intra.infineon.com/repo-staging](http://git-ore.aus.cypress.com/repo-staging)

For new assets, the current repo [https://gitlab.intra.infineon.com/repo-staging/asset-template](http://git-ore.aus.cypress.com/repo-staging/asset-template) should be used as a template to create and initialize the new repo and its settings.

1. Navigate to [https://gitlab.intra.infineon.com/repo-staging](https://gitlab.intra.infineon.com/repo-staging)

2. Click on **New project.** Click on **Import project** tab. Click on **Repo by URL**.

3. In **Git repository URL**, enter (notice the .git at end of URL): `https://gitlab.intra.infineon.com/repo-staging/asset-template.git`

4. In **Project name** and **Project slug**, enter the CE's repo name, example: _mtb-example-psoc6-hello-world_

5. In **Project description** enter the URL of the development repo, for example: [https://gitlab.intra.infineon.com/wpp/ce/mtb/mtb-example-psoc6-hello-world](https://gitlab.intra.infineon.com/wpp/ce/mtb/mtb-example-psoc6-hello-world)

6. Change **Visibility Level** to Public.

7. Click **Create project**. This completes the repo creation. All required repo settings are imported from the asset-template.

Ideally, nothing else will ever need to be done in this repo. Any changes to content in this repo will be done by the CI scripts executing in the development repo.
