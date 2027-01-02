# Ballgame

**Introduction**
 - Ballgame is a simple game.
 - Player moves the bowl left and right, in order to catch the ball and dodge bombs.

**C++ Edition**
 - This edition is written by me in Dev-C++.
 - You can play `ballgame.exe`, which supports Windows.
 ![C++ Edition](screenshots/C++_Edition.jpg)

**HTML Edition**
 - This edition is translated by Doubao(AI) based on my C++ codes.
 - You can play `ballgame.html`, which is designed for both mobile devices and computers.
 - Use Microsoft Edge to open `ballgame.html`.
 ![HTML Edition](screenshots/HTML_Edition.jpg)

**Instructions**
  - As I did not make an English Edition, you can check the English instructions below.
  - Help screen (press I):
    ```txt
    ===== Ballgame 4.0.1 =====

    [ENTITIES]
      o  ball    +5 pts, miss = over
      $  coin    +10 pts
      =  extend  bowl +2, max 9 cells
      *  bomb    catch = game over
      @  boss    good luck
    
    [CONTROLS]
      ← →        move left/right (hold)
      SPACE      start / pause / resume
      I          this help    K  back
      ESC        end round, save score
    
    [BOSS FIGHT]
      every 100 points triggers one
      dodge bombs till boss leaves

      press K to return
    ```

**Glossary**
  - Here are Chinese words you will see in the game. Sorry for lingual inconvenience.
    - `得分` → Score
    - `等级` → Level
    - `游戏结束` → Game Over
    - `游戏暂停` → Paused
    - `最高分` → Best
    - `开始/暂停` → Start/Pause
    - `说明` → Help
    - `返回` → Back
    - `退出` → Quit
