<?php
/**
 * @file
 * Reads the widget settings out of the embed code Grades.com gives.
 */

/**
 * Parses and rebuilds Grades.com widget embed code.
 *
 * Only data attributes of the widget element are kept. Scripts, styles and any
 * other markup in the pasted code are never stored or printed.
 *
 * This class uses plain PHP only (no Backdrop functions), so it can be tested
 * on its own.
 */
class GradesReviewsWidgetCode {

  /**
   * The widget's data attributes, or an empty array when there is no widget.
   *
   * @param string $code
   *   The pasted embed code.
   *
   * @return array
   *   Attribute values keyed by name without "data-", such as "key".
   */
  public static function parse($code) {
    $nodes = (new DOMXPath(self::load((string) $code)))->query('//*[@data-grades-widget]');
    $element = $nodes ? $nodes->item(0) : NULL;
    if (!$element instanceof DOMElement) {
      return array();
    }
    $settings = array();
    foreach ($element->attributes as $attribute) {
      if (preg_match('/^data-([a-z][a-z0-9-]{0,40})$/', $attribute->name, $match) && strlen($attribute->value) <= 500) {
        $settings[$match[1]] = $attribute->value;
      }
    }
    $type = isset($settings['grades-widget']) ? $settings['grades-widget'] : '';
    $key = isset($settings['key']) ? $settings['key'] : (isset($settings['showcase']) ? $settings['showcase'] : '');
    $valid = preg_match('/^[a-z]{1,30}$/', $type) && preg_match('/^[A-Za-z0-9_-]{1,120}$/', $key);
    return $valid ? $settings : array();
  }

  /**
   * The embed code for stored settings, to show in the form again.
   *
   * @param array $settings
   *   Settings from parse().
   *
   * @return string
   *   A widget element without any script, or '' when there are no settings.
   */
  public static function build(array $settings) {
    if (!$settings) {
      return '';
    }
    $attributes = '';
    foreach ($settings as $name => $value) {
      $attributes .= ' data-' . $name . '="' . self::escape($value) . '"';
    }
    return '<div' . $attributes . '></div>';
  }

  /**
   * The stored settings as HTML attributes for the widget element.
   *
   * Names are checked again, so a hand-edited configuration file can only add
   * data attributes.
   *
   * @param array $settings
   *   Settings from parse().
   *
   * @return array
   *   Attributes keyed by full name, such as "data-key".
   */
  public static function attributes(array $settings) {
    $attributes = array('class' => array('grades-widget'));
    foreach ($settings as $name => $value) {
      if (is_string($value) && preg_match('/^[a-z][a-z0-9-]{0,40}$/', (string) $name)) {
        $attributes['data-' . $name] = $value;
      }
    }
    return $attributes;
  }

  /**
   * The element to print: the rating pill sits inside a line of text.
   *
   * @param array $settings
   *   Settings from parse().
   *
   * @return string
   *   "span" for the pill, otherwise "div".
   */
  public static function tag(array $settings) {
    return isset($settings['grades-widget']) && $settings['grades-widget'] === 'pill' ? 'span' : 'div';
  }

  /**
   * Escapes text for an HTML attribute value.
   */
  protected static function escape($text) {
    return htmlspecialchars((string) $text, ENT_QUOTES | ENT_SUBSTITUTE, 'UTF-8');
  }

  /**
   * Loads an HTML fragment into a UTF-8 document, ignoring broken markup.
   */
  protected static function load($html) {
    $html = str_replace(array("\r\n", "\r"), "\n", $html);
    $document = '<!DOCTYPE html><html><head><meta http-equiv="Content-Type" content="text/html; charset=utf-8" /></head><body>' . $html . '</body></html>';
    $dom = new DOMDocument();
    // Pasted code may be any HTML soup; warnings are expected and not useful.
    @$dom->loadHTML($document, LIBXML_NOBLANKS);
    return $dom;
  }

}
