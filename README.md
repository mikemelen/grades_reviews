Grades.com Reviews
==================

Show your Google reviews and star ratings on your Backdrop CMS site with a
review widget from Grades.com. Place the block in any layout region, paste
your widget code, and your reviews stay up to date on their own.

The module adds a "Grades.com review widget" block. Pick any of the Grades.com
widget designs:

- Rating badge
- Review button
- Carousel
- Grid
- List with replies
- Spotlight quote
- Floating badge

Add as many widgets as you like, on one page or many. The widget script from
app.grades.com loads once per page, however many widgets are on it.

See all widget designs at https://www.grades.com/widgets and other platforms
Grades.com works with at https://www.grades.com/integrations.

Requirements
------------

- Backdrop CMS 1.x.
- A Grades.com plan with Review Widgets (Starter and up). See
  https://www.grades.com/widgets.

Installation
------------

- Install this module using the official Backdrop CMS instructions at
  https://docs.backdropcms.org/documentation/extend-with-modules.

Usage
-----

1. In Grades.com, open Review Widgets, choose a design and copy its code.
2. In Backdrop, go to Structure > Layouts (admin/structure/layouts) and edit
   the layout where the reviews should show, such as "Default Layout".
3. Select "Add block" in a region, then "Grades.com review widget".
4. Paste the code into "Widget code", select "Add block", then
   "Save layout".

To change a widget later, configure the block and paste the new code.

Privacy and security
--------------------

- Only the widget's settings (its data attributes) are saved in the layout.
  Scripts, styles and any other markup in the pasted code are never stored or
  printed.
- The module needs no API key. The key in the widget code is a publishable key
  that only reads public reviews.
- The visitor's browser loads the widget from app.grades.com. The widget sets
  no cookies and does no tracking.

Issues
------

Bugs and feature requests should be reported in
[the Issue Queue](https://github.com/backdrop-contrib/grades_reviews/issues).

For help with your Grades.com account or widgets, email support@grades.com.

Current Maintainers
-------------------

- Mike Melen (https://github.com/mikemelen) for Grades.com (support@grades.com).

Credits
-------

- Originally written for Drupal by Grades.com.
- Ported to Backdrop CMS by Grades.com.
- Written with the help of AI tools; all code was reviewed and tested by the
  maintainers.

License
-------

This project is GPL v2 software.
See the LICENSE.txt file in this directory for complete text.

The widget script at app.grades.com is not part of this project. It is loaded
by the visitor's browser and is covered by the Grades.com terms at
https://www.grades.com/terms.
