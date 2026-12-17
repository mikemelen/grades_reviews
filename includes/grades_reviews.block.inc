<?php
/**
 * @file
 * The Grades.com review widget block.
 */

/**
 * Shows a Grades.com review widget in a layout region.
 *
 * The block stores only the widget settings in the layout's configuration,
 * under block_settings.widget.
 */
class GradesReviewsWidgetBlock extends Block {

  /**
   * {@inheritdoc}
   */
  function __construct($plugin_name, array $data = array()) {
    parent::__construct($plugin_name, $data);
    $this->settings['block_settings'] += array('widget' => array());
  }

  /**
   * {@inheritdoc}
   */
  function getAdminPreview() {
    $settings = $this->settings['block_settings']['widget'];
    if (!empty($this->settings['admin_description']) || empty($settings['grades-widget'])) {
      return parent::getAdminPreview();
    }
    return '<p>' . t('Widget: @type', array('@type' => $settings['grades-widget'])) . '</p>';
  }

  /**
   * {@inheritdoc}
   */
  function getContent() {
    $settings = $this->settings['block_settings']['widget'];
    if (empty($settings)) {
      return '';
    }
    $tag = GradesReviewsWidgetCode::tag($settings);
    return array(
      '#markup' => '<' . $tag . backdrop_attributes(GradesReviewsWidgetCode::attributes($settings)) . '></' . $tag . '>',
      '#attached' => array(
        // Keyed by URL, so the loader is added once however many widgets show.
        'js' => array(
          GRADES_REVIEWS_LOADER_URL => array(
            'type' => 'external',
            'scope' => 'footer',
            'defer' => TRUE,
          ),
        ),
      ),
    );
  }

  /**
   * {@inheritdoc}
   */
  function form(&$form, &$form_state) {
    parent::form($form, $form_state);

    $form['code'] = array(
      '#type' => 'textarea',
      '#title' => t('Widget code'),
      '#description' => t('In Grades.com, open <a href="@url" target="_blank" rel="noopener">Review Widgets</a>, choose a design and copy its code here. Only the widget settings are saved, never scripts.', array(
        '@url' => 'https://my.grades.com/review-widgets',
      )),
      '#default_value' => GradesReviewsWidgetCode::build($this->settings['block_settings']['widget']),
      '#rows' => 5,
      '#required' => TRUE,
    );
  }

  /**
   * {@inheritdoc}
   */
  function formValidate($form, &$form_state) {
    parent::formValidate($form, $form_state);

    $code = isset($form_state['values']['code']) ? (string) $form_state['values']['code'] : '';
    if ($code !== '' && !GradesReviewsWidgetCode::parse($code)) {
      form_set_error('code', t('This is not a Grades.com widget code. Copy the whole code again from Review Widgets.'));
    }
  }

  /**
   * {@inheritdoc}
   */
  function formSubmit($form, &$form_state) {
    parent::formSubmit($form, $form_state);

    $this->settings['block_settings']['widget'] = GradesReviewsWidgetCode::parse((string) $form_state['values']['code']);
  }

}
