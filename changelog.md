## v1.0.5

- Updated to [Currency Reward API](mod:arcticwoof.currency-reward-api)

## v1.0.4

- Added [Currency Reward API](mod:arcticwoof.currency-reward-api) and replaced the old reward system with it
<mod:arcticwoof.currency-reward-api>
- Replaced `UploadActionPopup` with `geode::ProcessPopup`
- Added User Filtering on the Admin Panel
- Added Reason for changing banners/deleting banners/changing banner status on the Admin Panel
- Added Formatted Amethyst Label in the Shop and Gift Popup

## v1.0.3

- Re-added [Badgified API](mod:dasshu.badgified) support
- Stats Icon are clickable and shows what the stats are for
- Fixed the missing Supporter Badge on the User Cell
- Added Multiline support on Description TextInput on the Submit/Edit Banner Popup

## v1.0.2

- Fixed crash when tries to change the font of a label before creating it
- Fixed the Refund button not consistent with the other buttons in the Your Banners Popup

## v1.0.1

- Fixed Memory Leaked when loading/unloading banners
- Fixed Non-Compact Banners not being displayed correctly
- Fixed the User Cell background displaying black when the user has no banner equipped
- Fixed Text Input labels sized incorrectly *(caused by Geode bug)*
- Tweaked the User Cell and the Profile Banner Popup

## v1.0.0

- Bump to Geode v6
- Improved Banner Caching
- Improved Loading Banners, banners will only load when they are visible on the screen
- Improved Filtering and Sorting
- Updated Sprites
- Fixed crashes for low end devices when loading too many banners
- Fixed the Amethyst Reward Animation overlapping with the existing Current Reward Layer
- Added Favorite Banners, you can now favorite banners and filter them in the shop
- Added Disable Animated Background
- Added Disable Banner Leaderboard
- Added Top Sales on the Leaderboard
- Added Top Rate on the Leaderboard
- Added Comment Preview, you can now preview the banner with the comment on it
- Fixed bug where leaving the shop and navigating the shop breaks the shop
- Added Supporter Only Banners and Badge
- Added Gifting Amethyst to other players
- Added toggle to view compact or non-compact banners on the shop
- Refactored the Notification & Logs Popup
- Supporter: Delete/Modify your banners' images

## v0.1.8-beta.1

- Bump to Geode v5.10.1
- Migrated Badgify to [Badgified API](mod:dasshu.badgified)

<mod:dasshu.badgified>

- Fixed the crash where closing the UploadActionPopup before finishing the web requests
- Refactored the Completion Logic for the Amethysts Reward
- Refactored the Amethysts Animation Reward

<c-33333b>(dont complain why the amethysts overlaps with the orbs counter, I blame gd ahh code)</c>

- Added Animated Shop/Leaderboard Background
- Added Filter/Sort Label in the Shop Layer
- Improved Banners Caching
- Fixed issue where loading too many banners crashes the game on moblie (or devices with low memory)

## v0.1.7-beta.1

- Hotfix the amount text input not align correctly when limited is toggled
- Fixed mishandled argon authorization
- Fixed mishandled background coroutines running in the worker threads
- Fixed issue where loading badge in the profile page crashes the game
- Reason for approving/rejecting pending banners are now optional
- Added **Disable Reward Animation** in the mod settings

## v0.1.6-beta.1

- Fixed issue where amethysts reward is given even when the level is already beaten
- Replaced the Description text to use MDTextArea
- Added Profile Button on the User Banners on the top right of the popup
- Added Badge for **Admin** and **Staff** using [Badgify API](mod:alphalaneous.badgify)

<mod:alphalaneous.badgify>

- Added **Local Banners**, you can apply your own banners locally
- Added **Approve/Reject Reason** on the pending banners for Staff/Admins
- Submission Fee will **increase** when surpasses **100k** of the banner price
- Added Preview for Compact and Non-Compact mode

## v0.1.5-beta.1

- Added "Featured Banners" and filters banners to show only featured banners
- Added "Equip/Unequip" button on your banners popup
- Added "User's Banner Popup" that appears when clicking on the username in the banner
- Added "Top Earners" leaderboard, shows the top 100 earned players
- Fix issue where completing a platformer level doesn't reward amethysts
- Added "Total Equipped" when viewing other user's banners
- Added "User Equipped" & "User Bought" button on the info banner popup

## v0.1.4-beta.1

- Added Preview Banner button on the submission popup
- Added Refund Button on the pending banners in your banners popup
- Added "Limited Banners" filters
- Added "Info" button on the banner cells.
- Added the ability to change the amount of your limited banner
- Added "Recently Added", "Most Bought", "Most Equipped", "Highest Price", and "Lowest Price" sorting options

## v0.1.3-beta.1

- Stupid me forgot to actually remove that code that makes the first submission free of charge. im cringing
- Fixed the input filters on submitting banners

## v0.1.2-beta.1

- Fixed the amethyst rewards showing incorrectly
- Removed the scroll bar at the Shop due to overlapping with the pagenation buttons
- First Banner Submission is free of charge
- Fixed Moderation-related bugs
- Fixed a bug where completing a level in practice mode gives rewards
- Fixed the Amethyst Reward Animation not fitting correctly

## v0.1.1-beta.1

- For some reason, the Discord Invite got removed for no apparently reason lol
- Removed part of an anti-cheat
- Added Amethyst Reward Animation
- Fixed the Banner Size on the Purchase Item Popup
- Changed the caching system for the comment banners
- Fixed some crashes
- Added animated banners support
- Internal changes

## v0.1.0-beta.1

nameplate? more like banners
